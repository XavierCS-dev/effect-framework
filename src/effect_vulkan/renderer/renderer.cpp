#include "effect/image/image_data.h"
#include "effect/primitives/entity_data.h"
#include "effect/primitives/uniform_data.h"
#include "effect/primitives/vertex.h"
#include "effect_vulkan/buffers/buffer_builder.h"
#include "effect_vulkan/common.h"
#include "effect_vulkan/constants.h"
#include "effect_vulkan/data/triangle_data.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/pipeline/push_constants.h"
#include "effect_vulkan/renderer/renderer.h"
#include "effect_vulkan/swapchain/swapchain.h"
#include "effect_vulkan/synchronisation/barriers.h"
#include "glm/detail/qualifier.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/matrix_transform.hpp"
#include "glm/ext/vector_float3.hpp"
#include "glm/ext/vector_float4.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/trigonometric.hpp"
#include <array>
#include <cstring>
#include <print>

#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

void Renderer::idle() { m_device.device().waitIdle(); }

void Renderer::resize(uint32_t width, uint32_t height) {
    m_swapchain.resize_swapchain(m_device,
                                 vk::Extent2D{width = width, height = height});
}

std::pair<Instance, vk::SurfaceKHR> Renderer::destroy() {
    m_uniform_data.destroy(m_device);
    m_entity_data.destroy(m_device);
    m_texture_pool.destroy(m_device);
    m_queue.destroy(m_device);
    m_depth_image.destroy(m_device);
    m_data_writer.destroy(m_device);
    m_vertex_buffer.destroy(m_device);
    m_index_buffer.destroy(m_device);
    m_draw_image.destroy(m_device);
    m_draw_pipeline.destroy(m_device);
    m_post_process_pipeline.destroy(m_device);
    m_device.device().destroyDescriptorSetLayout(m_draw_image_set.layout);
    m_descriptor_pool.destroy(m_device);
    for (auto& frame : m_frames) {
        frame.destroy(m_device);
    }
    auto surface = m_swapchain.surface();
    m_swapchain.destroy(m_device);
    m_device.destroy();
    return {std::move(m_instance), surface};
}

void Renderer::init_data(effect::ImageData grass_top,
                         effect::ImageData grass_side,
                         effect::ImageData grass_bottom) {
    auto& top_tex = m_texture_pool.create_texture(grass_top, m_device, m_queue,
                                                  m_data_writer);
    auto& side_tex = m_texture_pool.create_texture(grass_side, m_device,
                                                   m_queue, m_data_writer);
    auto& bottom_tex = m_texture_pool.create_texture(grass_bottom, m_device,
                                                     m_queue, m_data_writer);
    std::array<Vertex, 24> vertices = {
        // FRONT
        Vertex{{0.5, 0.5, -0.5}, {1.0, 0.0}, side_tex.id},
        Vertex{{-0.5, 0.5, -0.5}, {0.0, 0.0}, side_tex.id},
        Vertex{{-0.5, -0.5, -0.5}, {0.0, 1.0}, side_tex.id},
        Vertex{{0.5, -0.5, -0.5}, {1.0, 1.0}, side_tex.id},
        // BACK
        Vertex{{-0.5, 0.5, 0.5}, {1.0, 0.0}, side_tex.id},
        Vertex{{0.5, 0.5, 0.5}, {0.0, 0.0}, side_tex.id},
        Vertex{{0.5, -0.5, 0.5}, {0.0, 1.0}, side_tex.id},
        Vertex{{-0.5, -0.5, 0.5}, {1.0, 1.0}, side_tex.id},
        // TOP
        Vertex{{0.5, 0.5, 0.5}, {0.0, 1.0}, top_tex.id},
        Vertex{{-0.5, 0.5, 0.5}, {1.0, 1.0}, top_tex.id},
        Vertex{{-0.5, 0.5, -0.5}, {1.0, 0.0}, top_tex.id},
        Vertex{{0.5, 0.5, -0.5}, {0.0, 0.0}, top_tex.id},
        // BOTTOM
        Vertex{{0.5, -0.5, -0.5}, {0.0, 1.0}, bottom_tex.id},
        Vertex{{-0.5, -0.5, -0.5}, {1.0, 1.0}, bottom_tex.id},
        Vertex{{-0.5, -0.5, 0.5}, {1.0, 0.0}, bottom_tex.id},
        Vertex{{0.5, -0.5, 0.5}, {0.0, 0.0}, bottom_tex.id},
        // LEFT
        Vertex{{-0.5, 0.5, -0.5}, {1.0, 0.0}, side_tex.id},
        Vertex{{-0.5, 0.5, 0.5}, {0.0, 0.0}, side_tex.id},
        Vertex{{-0.5, -0.5, 0.5}, {0.0, 1.0}, side_tex.id},
        Vertex{{-0.5, -0.5, -0.5}, {1.0, 1.0}, side_tex.id},
        // RIGHT
        Vertex{{0.5, 0.5, 0.5}, {1.0, 0.0}, side_tex.id},
        Vertex{{0.5, 0.5, -0.5}, {0.0, 0.0}, side_tex.id},
        Vertex{{0.5, -0.5, -0.5}, {0.0, 1.0}, side_tex.id},
        Vertex{{0.5, -0.5, 0.5}, {1.0, 1.0}, side_tex.id},
    };
    std::array<uint32_t, 36> indices{};
    auto vertex_index = 0;
    for (auto i = 0; i < 36; i += 6) {
        indices[i + 0] = 0 + vertex_index;
        indices[i + 1] = 1 + vertex_index;
        indices[i + 2] = 2 + vertex_index;
        indices[i + 3] = 0 + vertex_index;
        indices[i + 4] = 2 + vertex_index;
        indices[i + 5] = 3 + vertex_index;
        vertex_index += 4;
    }

    m_data_writer.write_data<Vertex>(m_device, vertices, m_vertex_buffer,
                                     m_queue);
    m_data_writer.write_data<uint32_t>(m_device, indices, m_index_buffer,
                                       m_queue);

    std::array<effect::EntityData, 3> entity_data = {};
    auto model_a = glm::identity<glm::mat4>();
    model_a = glm::translate(model_a, {1.0, 0.0, 4.0});
    model_a = glm::rotate(model_a, glm::radians(-50.0f), {1.0f, -1.0, 1.0});
    auto model_b = glm::identity<glm::mat4>();
    model_b = glm::rotate(model_b, glm::radians(0.0f), {1.0f, 0.0, 0.0});
    model_b = glm::translate(model_b, {-1.0, 0.0, 3.0});

    auto model_c = glm::identity<glm::mat4>();
    model_c = glm::translate(model_c, {-1.0, 0.0, 10.0});
    model_c = glm::rotate(model_c, glm::radians(0.0f), {1.0f, 0.0, 0.0});
    entity_data[0] = {model_a};
    entity_data[1] = {model_b};
    entity_data[2] = {model_c};

    m_data_writer.write_data<EntityData>(m_device, entity_data, m_entity_data,
                                         m_queue);

    std::vector<UniformData> uniform_data_raw = {{m_projection, m_view}};

    m_data_writer.write_data<UniformData>(m_device, uniform_data_raw,
                                          m_uniform_data, m_queue);

    auto uniform_desc_info = vk::DescriptorBufferInfo{}
                                 .setBuffer(m_uniform_data.buffer())
                                 .setOffset(0)
                                 .setRange(vk::WholeSize);

    auto uniform_desc_write =
        vk::WriteDescriptorSet{}
            .setPBufferInfo(&uniform_desc_info)
            .setDstArrayElement(0)
            .setDstBinding(0)
            .setDescriptorCount(1)
            .setDescriptorType(vk::DescriptorType::eUniformBuffer)
            .setDstSet(m_texture_pool.set());
    m_device.device().updateDescriptorSets(uniform_desc_write, {});
}

void Renderer::draw() {
    auto frame_num = m_frame % FRAMES_IN_FLIGHT;
    auto& current_frame = m_frames.at(frame_num);
    current_frame.wait_and_reset(m_device);
    m_swapchain.next_image(m_device, current_frame, frame_num);
    auto cmd = current_frame.command_buffer();
    auto begin_info = vk::CommandBufferBeginInfo{};
    cmd.begin(begin_info);
    auto clear_value = vk::ClearValue{}.setColor({0.0f, 0.0, 0.0, 1.0});
    api::vulkan::insert_barrier(cmd, BarrierType::eDrawImageUndefinedToDraw,
                                m_draw_image.image());
    api::vulkan::insert_barrier(cmd, BarrierType::eDepthImageUndefinedToDraw,
                                m_depth_image.image());

    auto depth_clear = vk::ClearValue{}.setDepthStencil(
        vk::ClearDepthStencilValue{}.setDepth(0.0));
    auto rendering_attachment_info =
        vk::RenderingAttachmentInfo{}
            .setImageView(m_draw_image.image_view())
            .setImageLayout(vk::ImageLayout::eColorAttachmentOptimal)
            .setLoadOp(vk::AttachmentLoadOp::eClear)
            .setStoreOp(vk::AttachmentStoreOp::eStore)
            .setClearValue(clear_value);
    auto depth_attachment_info =
        vk::RenderingAttachmentInfo{}
            .setImageView(m_depth_image.image_view())
            .setImageLayout(vk::ImageLayout::eDepthAttachmentOptimal)
            .setLoadOp(vk::AttachmentLoadOp::eClear)
            .setStoreOp(vk::AttachmentStoreOp::eStore)
            .setClearValue(depth_clear);
    auto rendering_info = vk::RenderingInfo{}
                              .setRenderArea(vk::Rect2D{vk::Offset2D{0, 0},
                                                        m_draw_image.extent()})
                              .setLayerCount(1)
                              .setColorAttachments(rendering_attachment_info)
                              .setPDepthAttachment(&depth_attachment_info);
    cmd.beginRendering(rendering_info);
    cmd.bindPipeline(vk::PipelineBindPoint::eGraphics,
                     m_draw_pipeline.pipeline());
    // Flip viewport
    cmd.setViewport(
        0, vk::Viewport{}
               .setX(0)
               .setY(m_swapchain.extent().height)
               .setMinDepth(0.0)
               .setMaxDepth(1.0)
               .setWidth(m_swapchain.extent().width)
               .setHeight(-static_cast<int32_t>(m_swapchain.extent().height)));
    cmd.setScissor(0, vk::Rect2D{vk::Offset2D{0, 0}, m_draw_image.extent()});
    const auto push_constants = PushConstants{m_vertex_buffer.address(m_device),
                                              m_entity_data.address(m_device)};
    cmd.pushConstants(m_draw_pipeline.layout(),
                      vk::ShaderStageFlagBits::eVertex, 0,
                      sizeof(PushConstants), &push_constants);
    cmd.bindIndexBuffer(m_index_buffer.buffer(), 0, vk::IndexType::eUint32);
    cmd.bindDescriptorSets(vk::PipelineBindPoint::eGraphics,
                           m_draw_pipeline.layout(), 0, m_texture_pool.set(),
                           {});

    cmd.drawIndexed(36, 3, 0, 0, 0);
    cmd.endRendering();

    api::vulkan::insert_barrier(cmd, BarrierType::eDrawImageDrawToSampled,
                                m_draw_image.image());

    // ====================================================================
    api::vulkan::insert_barrier(cmd, BarrierType::eSwapchainUndefinedToDraw,
                                current_frame.swapchain_image);
    rendering_attachment_info =
        vk::RenderingAttachmentInfo{}
            .setImageView(current_frame.swapchain_image_view)
            .setImageLayout(vk::ImageLayout::eColorAttachmentOptimal)
            .setLoadOp(vk::AttachmentLoadOp::eDontCare)
            .setStoreOp(vk::AttachmentStoreOp::eStore);
    rendering_info =
        vk::RenderingInfo{}
            .setRenderArea(vk::Rect2D{vk::Offset2D{0, 0}, m_swapchain.extent()})
            .setLayerCount(1)
            .setColorAttachments(rendering_attachment_info);
    cmd.beginRendering(rendering_info);
    cmd.bindPipeline(vk::PipelineBindPoint::eGraphics,
                     m_post_process_pipeline.pipeline());
    cmd.bindDescriptorSets(vk::PipelineBindPoint::eGraphics,
                           m_post_process_pipeline.layout(), 0,
                           m_draw_image_set.set, {});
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

    api::vulkan::insert_barrier(cmd, BarrierType::eSwapchainDrawToPresent,
                                current_frame.swapchain_image);
    cmd.end();
    m_queue.submit(current_frame);
    m_swapchain.present(m_queue, m_device);
    m_frame += 1;
}
