#include "effect/gltf/gltf_loader.h"
#include "effect/primitives/model_data.h"
#include "effect/primitives/render_instance_data.h"
#include "effect/primitives/uniform_data.h"
#include "effect_vulkan/constants.h"
#include "effect_vulkan/data/load_data.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/pipeline/push_constants.h"
#include "effect_vulkan/renderer/renderer.h"
#include "effect_vulkan/rendering/draw_cmd.h"
#include "effect_vulkan/rendering/render_context.h"
#include "effect_vulkan/scene/scene_renderer.h"
#include "effect_vulkan/swapchain/swapchain.h"
#include "effect_vulkan/synchronisation/barriers.h"
#include "glm/ext/matrix_clip_space.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/matrix_transform.hpp"
#include "glm/ext/vector_float3.hpp"
#include "glm/trigonometric.hpp"

#include <array>
#include <iostream>
#include <print>
#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

void Renderer::idle() { m_device.device().waitIdle(); }

void Renderer::resize(uint32_t width, uint32_t height) {
    m_swapchain.resize_swapchain(m_device, vk::Extent2D{width, height});
}

std::pair<Instance, vk::SurfaceKHR> Renderer::destroy() {
    m_queue.destroy(m_device);
    m_scene_data.destroy(m_device);
    m_depth_image.destroy(m_device);
    m_data_writer.destroy(m_device);
    m_post_process_pipeline.destroy(m_device);
    for (auto& frame : m_frames) {
        frame.destroy(m_device);
    }
    auto surface = m_swapchain.surface();
    m_swapchain.destroy(m_device);
    m_post_process_pool.destroy(m_device);
    m_post_process_set.destroy(m_device);
    m_device.destroy();
    return {std::move(m_instance), surface};
}

void Renderer::load_node(effect::GLTFAssetLoader& loader, uint32_t node_idx) {
    m_loaded_nodes.push_back(load_gltf_node(m_device, m_queue, m_data_writer,
                                            loader, m_scene_data, node_idx));
}

effect::TextureID Renderer::load_texture(const CombinedImage& image,
                                         SamplerID sampler) {
    ModelImage model_image{image.name, image.data};
    return m_scene_data.insert_texture(m_device, m_queue, m_data_writer,
                                       model_image, sampler);
}

effect::SamplerID Renderer::load_sampler(const CombinedSampler& sampler) {
    ModelSampler model_sampler{"", sampler.mag_filter, sampler.min_filter};
    return m_scene_data.insert_sampler(m_device, model_sampler);
}

effect::MaterialID Renderer::load_material(const CombinedMaterial& material) {
    ModelMaterial model_material{material.name,     {},
                                 material.texture,  material.sampler,
                                 material.metallic, material.roughness};
    return m_scene_data.insert_material(model_material);
}

effect::MeshID Renderer::load_mesh(const CombinedMesh& mesh) {
    return m_scene_data.insert_mesh(m_device, m_queue, m_data_writer, mesh);
}

effect::RenderInstanceBlockID
Renderer::load_instances(std::span<RenderInstanceData> data, MeshID mesh) {
    return m_scene_data.insert_instances(m_device, m_queue, m_data_writer, data,
                                         mesh, m_frame % FRAMES_IN_FLIGHT);
}

void Renderer::update_camera(const Camera& camera) {
    UniformData uniform_data{camera.projection, camera.view, {}, {}};
    m_scene_data.update_uniforms(m_device, m_queue, m_data_writer, uniform_data,
                                 m_frame % FRAMES_IN_FLIGHT);
}

void Renderer::update_instances(RenderInstanceBlockID block_id,
                                std::span<RenderInstanceData> data) {
    m_scene_data.update_instances(m_device, m_queue, m_data_writer, block_id,
                                  data, m_frame % FRAMES_IN_FLIGHT);
}

void Renderer::remove_texture(TextureID id) {
    m_scene_data.remove_texture(m_device, id);
}

void Renderer::remove_instance_block(RenderInstanceBlockID id) {
    m_scene_data.remove_instance_block(id);
}

void Renderer::remove_mesh(MeshID id) { m_scene_data.remove_mesh(id); }

void Renderer::remove_material(MaterialID id) {
    m_scene_data.remove_material(id);
}

void Renderer::remove_sampler(SamplerID id) {
    m_scene_data.remove_sampler(m_device, id);
}

void Renderer::regenerate_draws(std::span<RenderNode> nodes) {
    for (auto& node : nodes) {
        node.draws.clear();
#ifndef NDEBUG
        assert(m_scene_data.meshes().contains(node.mesh));
        assert(m_scene_data.instances().contains(node.instance_block));
        auto& mesh_data = m_scene_data.meshes().get(node.mesh).value().get();
        auto& render_instance =
            m_scene_data.instances().get(node.instance_block).value().get();
#else
        auto& mesh_data = (*data.meshes.get(mesh)).get();
        auto& render_instance = (*data.instances.get(instance_block)).get();
#endif
        for (auto& surface : mesh_data.surfaces) {
#ifndef NDEBUG
            assert(m_scene_data.materials().contains(surface.material));
            auto& material =
                m_scene_data.materials().get(surface.material).value().get();
#else
            auto& material = (*data.materials.get(surface.material)).get();
#endif
#ifndef NDEBUG
            assert(m_scene_data.textures().contains_texture(material.texture));
            assert(m_scene_data.textures().contains_sampler(material.sampler));
#endif
            node.draws.emplace_back(
                surface.index_count, render_instance.count,
                surface.index_offset, surface.vertex_offset,
                render_instance.first_instance,
                FragmentPushConstants{
                    static_cast<uint32_t>(material.texture.index),
                    static_cast<uint32_t>(material.sampler.index)});
        }
    }
}

void Renderer::draw() {
    auto frame_num = m_frame % FRAMES_IN_FLIGHT;
    auto& current_frame = m_frames.at(frame_num);
    current_frame.wait_and_reset(m_device);
    m_scene_data.flush_transfers(m_device, m_queue, m_data_writer, frame_num);
    m_swapchain.next_image(m_device, current_frame, frame_num);
    regenerate_draws(m_loaded_nodes);
    auto cmd = current_frame.command_buffer();
    auto begin_info = vk::CommandBufferBeginInfo{};
    cmd.begin(begin_info);
    api::vulkan::insert_image_barrier(
        cmd, BarrierType::eDrawImageUndefinedToDraw,
        m_scene_data.target_image().image(),
        m_scene_data.target_image().subresource_range());
    api::vulkan::insert_image_barrier(
        cmd, BarrierType::eDepthImageUndefinedToDraw, m_depth_image.image(),
        m_depth_image.subresource_range());
    api::vulkan::insert_image_barrier(cmd,
                                      BarrierType::eSwapchainUndefinedToDraw,
                                      current_frame.swapchain_image);
    auto render_ctx = RenderContext::from_scene(
        m_device, m_scene_data, m_scene_data.target_image().extent(),
        m_depth_image.image_view(), frame_num);

    auto scene_renderer = SceneRenderer{render_ctx, cmd};
    scene_renderer.begin();
    for (auto& node : m_loaded_nodes) {
        scene_renderer.draw(node.draws);
    }
    scene_renderer.end();

    api::vulkan::insert_image_barrier(
        cmd, BarrierType::eDrawImageDrawToLocalRead,
        m_scene_data.target_image().image(),
        m_scene_data.target_image().subresource_range(),
        vk::DependencyFlagBits::eByRegion);

    // ====================================================================
    auto rendering_attachment_info =
        vk::RenderingAttachmentInfo{}
            .setImageView(current_frame.swapchain_image_view)
            .setImageLayout(vk::ImageLayout::eColorAttachmentOptimal)
            .setLoadOp(vk::AttachmentLoadOp::eDontCare)
            .setStoreOp(vk::AttachmentStoreOp::eStore);
    auto rendering_info =
        vk::RenderingInfo{}
            .setRenderArea(vk::Rect2D{vk::Offset2D{0, 0}, m_swapchain.extent()})
            .setLayerCount(1)
            .setColorAttachments(rendering_attachment_info);
    cmd.beginRendering(rendering_info);
    cmd.bindPipeline(vk::PipelineBindPoint::eGraphics,
                     m_post_process_pipeline.pipeline());
    cmd.bindDescriptorSets(vk::PipelineBindPoint::eGraphics,
                           m_post_process_pipeline.layout(), 0,
                           m_post_process_set.set, {});
    cmd.setViewport(
        0, vk::Viewport{}
               .setX(0)
               .setY(m_swapchain.extent().height)
               .setMinDepth(0.0)
               .setMaxDepth(1.0)
               .setWidth(m_swapchain.extent().width)
               .setHeight(-static_cast<int32_t>(m_swapchain.extent().height)));
    cmd.setScissor(0, vk::Rect2D{vk::Offset2D{0, 0}, m_swapchain.extent()});

    cmd.draw(3, 1, 0, 0);
    cmd.endRendering();

    api::vulkan::insert_image_barrier(cmd, BarrierType::eSwapchainDrawToPresent,
                                      current_frame.swapchain_image);
    cmd.end();
    m_queue.submit(current_frame);
    m_swapchain.present(m_queue, m_device);
    m_frame += 1;
}
