#include "effect/gltf/gltf_loader.h"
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

    loader.nodes[0].transform =
        glm::translate(glm::identity<glm::mat4>(), {-2.0f, 0.0, 0.0});

    m_loaded_nodes.push_back(load_gltf_node(m_device, m_queue, m_data_writer,
                                            loader, m_scene_data, node_idx));

    loader.nodes[0].transform =
        glm::translate(glm::identity<glm::mat4>(), {1.0f, 0.0, 0.0});
    loader.nodes[0].transform = glm::rotate(
        loader.nodes[0].transform, glm::radians(60.0f), {1.0f, 0.0, 0.0});

    m_loaded_nodes.push_back(load_gltf_node(m_device, m_queue, m_data_writer,
                                            loader, m_scene_data, node_idx));

    loader.nodes[0].transform =
        glm::translate(glm::identity<glm::mat4>(), {0.0f, 0.0, 0.0});
    loader.nodes[0].transform = glm::rotate(
        loader.nodes[0].transform, glm::radians(60.0f), {.0f, 1.0, 0.0});
    m_loaded_nodes.push_back(load_gltf_node(m_device, m_queue, m_data_writer,
                                            loader, m_scene_data, node_idx));
}

void Renderer::draw() {
    auto frame_num = m_frame % FRAMES_IN_FLIGHT;
    auto& current_frame = m_frames.at(frame_num);
    current_frame.wait_and_reset(m_device);
    m_scene_data.flush_transfers(m_device, m_queue, m_data_writer, frame_num);
    m_swapchain.next_image(m_device, current_frame, frame_num);

    static float rot = 0.0;
    auto render_instance_data = RenderInstanceData{};
    render_instance_data.transformation =
        glm::translate(glm::identity<glm::mat4>(), {0.0f, 0.0, 0.0});

    auto another_instance = render_instance_data;
    another_instance.transformation =
        glm::translate(glm::identity<glm::mat4>(), {0.0f, 0.0, 3.0});

    render_instance_data.transformation =
        glm::rotate(render_instance_data.transformation, glm::radians(rot * 4),
                    {0.0f, 1.0, 0.0});
    another_instance.transformation =
        glm::rotate(another_instance.transformation, glm::radians(rot * 2),
                    {0.0f, 1.0, 0.0});
    std::vector<RenderInstanceData> instance_data = {render_instance_data,
                                                     another_instance};
    m_scene_data.update_instances(m_device, m_queue, m_data_writer,
                                  m_loaded_nodes[2].instance_block,
                                  instance_data, frame_num);
    m_loaded_nodes[2].regenerate_draws(m_scene_data);
    m_loaded_nodes[0].regenerate_draws(m_scene_data);
    rot += 1.0;
    [[maybe_unused]]
    glm::mat4 view_matrix =
        glm::lookAtLH(glm::vec3{0.0f, 0.0f, -10.0f},
                      glm::vec3{0.0f, 0.0f, 1.0f}, glm::vec3{0.0f, 1.0f, 0.0f});
    auto projection_matrix =
        glm::perspective(glm::radians(60.0f),
                         static_cast<float>(m_swapchain.extent().width) /
                             m_swapchain.extent().height,
                         10000.0f, 0.1f);

    view_matrix =
        glm::rotate(view_matrix, glm::radians(rot), glm::vec3{0.0f, 1.0, 0.0});
    auto data = UniformData{};
    data.view_matrix = view_matrix;
    data.projection_matrix = projection_matrix;
    m_scene_data.update_uniforms(m_device, m_queue, m_data_writer, data,
                                 frame_num);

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
