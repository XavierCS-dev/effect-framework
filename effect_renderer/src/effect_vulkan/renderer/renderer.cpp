#include "effect_common/debug/debug_ui.hpp"
#include "effect_debug/debug_ui_builder.h"
#include "effect_renderer/primitives/render_node.hpp"
#include "effect_renderer/primitives/uniform_data.hpp"
#include "effect_renderer/renderer/instance.hpp"
#include "effect_renderer/scene_data/scene_data.hpp"
#include "effect_vulkan/constants.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/rendering/render_context.h"
#include "effect_vulkan/scene/scene_renderer.h"
#include "effect_vulkan/synchronisation/barriers.h"
#include "imgui_impl_vulkan.h"
#include <cstdint>
#include <effect_debug/debug_ui_builder.h>
#include <effect_renderer/renderer/renderer.hpp>
#include <optional>
#include <print>
#include <utility>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::renderer;

void Renderer::idle() { m_device.device().waitIdle(); }

void Renderer::resize(uint32_t width, uint32_t height) {
    m_device.device().waitIdle();

    m_swapchain.resize_swapchain(m_device, vk::Extent2D{width, height});
    m_scene_data.resize_target_image(m_device, width, height);
    m_post_process_pool.write_image_descriptor_set(
        m_device, m_post_process_set, vk::ImageLayout::eRenderingLocalRead,
        vk::DescriptorType::eInputAttachment,
        m_scene_data.target_image().image_view(),
        m_scene_data.target_image().sampler());
    m_depth_image.resize(m_device, width, height);
    // TODO: Is this needed?
    begin_frame(m_frame_indices.frame_index);
}

std::pair<Instance, vk::SurfaceKHR> Renderer::destroy() {
    idle();
    m_transfer_queue->destroy(m_device);
    m_scene_data.destroy(m_device);
    m_queue.destroy(m_device);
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

void Renderer::begin_frame(uint64_t frame_index) {
    m_frame_indices = {.frame_index = frame_index,
                       .flight_index =
                           frame_index % api::vulkan::FRAMES_IN_FLIGHT};
    auto& current_frame = m_frames.at(m_frame_indices.flight_index);
    m_scene_data.reset_instance_offset(m_frame_indices.flight_index);
    current_frame.wait_and_reset(m_device);
    m_transfer_queue->begin_frame(m_frame_indices.flight_index);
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
        auto& mesh_data = (*(m_scene_data.meshes().get(node.mesh))).get();
        auto& render_instance =
            (*(m_scene_data.instances().get(node.instance_block))).get();
#endif
        for (auto& surface : mesh_data.surfaces) {
#ifndef NDEBUG
            assert(m_scene_data.materials().contains(surface.material));
            auto& material =
                m_scene_data.materials().get(surface.material).value().get();
#else
            auto& material =
                (*(m_scene_data.materials().get(surface.material))).get();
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

void Renderer::draw(std::span<RenderNode> render_nodes) {
    auto frame_num = m_frame_indices.flight_index;
    auto& current_frame = m_frames.at(frame_num);
    m_swapchain.next_image(m_device, current_frame, frame_num);

    auto cmd = current_frame.command_buffer();
    auto begin_info = vk::CommandBufferBeginInfo{};
    cmd.begin(begin_info);
    api::vulkan::insert_image_barrier(
        cmd, api::vulkan::BarrierType::eDrawImageUndefinedToDraw,
        m_scene_data.target_image().image(),
        m_scene_data.target_image().subresource_range());
    api::vulkan::insert_image_barrier(
        cmd, api::vulkan::BarrierType::eDepthImageUndefinedToDraw,
        m_depth_image.image(), m_depth_image.subresource_range());
    api::vulkan::insert_image_barrier(
        cmd, api::vulkan::BarrierType::eSwapchainUndefinedToDraw,
        current_frame.swapchain_image);
    auto render_ctx = api::vulkan::RenderContext::from_scene(
        m_device, m_scene_data, m_scene_data.target_image().extent(),
        m_depth_image.image_view(), frame_num);

    auto scene_renderer = api::vulkan::SceneRenderer{render_ctx, cmd};
    scene_renderer.begin();
    for (const auto& node : render_nodes) {
        scene_renderer.draw(node.draws);
    }
    scene_renderer.end();

    api::vulkan::insert_image_barrier(
        cmd, api::vulkan::BarrierType::eDrawImageDrawToLocalRead,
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

    if (m_debug_ui) {
        auto& ui = m_debug_ui.value().get();
        ui.render(cmd);
    }

    cmd.endRendering();

    api::vulkan::insert_image_barrier(
        cmd, api::vulkan::BarrierType::eSwapchainDrawToPresent,
        current_frame.swapchain_image);
    cmd.end();
    m_queue.submit(current_frame, m_transfer_queue.get());
    m_swapchain.present(m_queue, m_device);
}

DebugUI Renderer::create_debug_ui(SDL_Window* window) {
    return DebugUIBuilder{}
        .set_physical_device(m_device.physical_device())
        .set_device(m_device.device())
        .set_instance(m_instance.instance())
        .set_queue(m_queue.queue())
        .set_queue_family(m_queue.queue_family())
        .set_target_format(m_swapchain.format())
        .set_depth_format(m_depth_image.format())
        .set_window(window)
        .build();
}

void Renderer::destroy_debug_ui(DebugUI ui) {
    ui.destroy();
    m_device.device().destroyDescriptorPool(ui.m_descriptor_pool);
}

void Renderer::set_debug_ui(const DebugUI& ui) { m_debug_ui.emplace(ui); }

void Renderer::update_instances(
    EfeRenderInstanceBlockID block_id,
    std::span<renderer::RenderInstanceData> instance_data) {
    m_scene_data.update_instances(m_device, m_queue, m_data_writer, block_id,
                                  instance_data, m_frame_indices.flight_index);
}

void Renderer::update_uniforms(const renderer::UniformData& uniform_data) {
    m_scene_data.update_uniforms(m_device, m_transfer_queue.get(),
                                 m_data_writer, uniform_data,
                                 m_frame_indices.flight_index);
}

EfeSamplerID
Renderer::insert_sampler(const renderer::CombinedSampler& sampler) {
    return m_scene_data.insert_sampler(m_device, sampler);
}

EfeTextureID Renderer::insert_texture(const renderer::CombinedImage& image,
                                      EfeSamplerID sampler) {
    return m_scene_data.insert_texture(m_device, m_queue, m_data_writer, image,
                                       sampler);
}

EfeMaterialID
Renderer::insert_material(const renderer::CombinedMaterial& material) {
    return m_scene_data.insert_material(material);
}

EfeMeshID Renderer::insert_mesh(const renderer::CombinedMesh& mesh) {
    return m_scene_data.insert_mesh(m_device, m_queue, m_data_writer, mesh);
}

EfeRenderInstanceBlockID
Renderer::insert_intances(std::span<renderer::RenderInstanceData> instance_data,
                          EfeMeshID mesh) {
    return m_scene_data.insert_instances(m_device, m_queue, m_data_writer,
                                         instance_data, mesh,
                                         m_frame_indices.flight_index);
}

void Renderer::export_buffer_data(std::span<RenderNode> render_nodes,
                                  DebugInfo& debug_info) {
    for (auto& node : render_nodes) {
        auto block = m_scene_data.instances().get(node.instance_block);
        debug_info.instance_count += block->get().count;
    }
    debug_info.instance_buffer_size =
        m_scene_data.instance_buffer_size(m_frame_indices.flight_index);
    debug_info.staging_buffer_size =
        m_scene_data.frame_staging_buffer().allocator().capacity();
}

void Renderer::remove_instances(EfeRenderInstanceBlockID id) {
    m_scene_data.remove_instance_block(id);
}
