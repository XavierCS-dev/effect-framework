#include "renderer.h"
#include "depth_image.h"
#include "effect_debug.h"
#include "image.h"
#include "image_descriptors.h"
#include "image_writer.h"
#include "push_constants.h"
#include "swapchain.h"
#include <math.h>
#include <print>
#include <unistd.h>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect;

EffectError Renderer::draw() {
    this->m_draw_image.to_render_attachment_out(this->m_command_pool);
    m_depth_image.transition(m_command_pool);

    auto colour_attachment = vk::RenderingAttachmentInfo{}
                                 .setImageLayout(this->m_draw_image.layout())
                                 .setImageView(this->m_draw_image.image_view())
                                 .setLoadOp(vk::AttachmentLoadOp::eLoad)
                                 .setStoreOp(vk::AttachmentStoreOp::eStore);
    auto depth_attachment =
        vk::RenderingAttachmentInfo{}
            .setImageLayout(m_depth_image.layout())
            .setImageView(m_depth_image.image_view())
            .setLoadOp(vk::AttachmentLoadOp::eClear)
            .setStoreOp(vk::AttachmentStoreOp::eStore)
            .setClearValue(vk::ClearValue{}.setDepthStencil(
                vk::ClearDepthStencilValue{}.setDepth(0.0f)));
    auto rendering_info =
        vk::RenderingInfo{}
            .setRenderArea(vk::Rect2D{}.setOffset({}).setExtent(
                {this->m_draw_image.extent().width,
                 this->m_draw_image.extent().height}))
            .setLayerCount(1)
            .setColorAttachmentCount(1)
            .setColorAttachments(colour_attachment)
            .setPDepthAttachment(&depth_attachment);
    auto viewport = vk::Viewport{}
                        .setX(0)
                        .setY(this->m_draw_image.extent().height)
                        .setWidth(this->m_draw_image.extent().width)
                        .setHeight(-static_cast<int32_t>(
                            this->m_draw_image.extent().height))
                        .setMinDepth(0)
                        .setMaxDepth(1);
    auto scissor = vk::Rect2D{}.setOffset({0, 0}).setExtent(
        {this->m_draw_image.extent().width,
         this->m_draw_image.extent().height});

    this->m_command_pool.record([&](vk::CommandBuffer cmd) {
        cmd.beginRendering(rendering_info);
        cmd.bindPipeline(vk::PipelineBindPoint::eGraphics,
                         this->m_graphics_pipeline.pipeline());
        cmd.setViewport(0, 1, &viewport);
        cmd.setScissor(0, 1, &scissor);

        auto push_constants = PushConstants{};
        push_constants.camera_matrix = m_camera.projection() * m_camera.view();
        push_constants.vertex_buffer_address =
            this->m_toy_mesh.vertex_buffer_address;
        cmd.pushConstants(this->m_graphics_pipeline.layout(),
                          vk::ShaderStageFlagBits::eVertex, 0,
                          sizeof(PushConstants), &push_constants);
        cmd.bindIndexBuffer(this->m_toy_mesh.index_buffer.buffer(), 0,
                            vk::IndexType::eUint32);

        cmd.drawIndexed(36, 1, 0, 0, 0);

        push_constants.vertex_buffer_address =
            m_toy_mesh_two.vertex_buffer_address;
        cmd.pushConstants(this->m_graphics_pipeline.layout(),
                          vk::ShaderStageFlagBits::eVertex, 0,
                          sizeof(PushConstants), &push_constants);
        cmd.bindIndexBuffer(this->m_toy_mesh_two.index_buffer.buffer(), 0,
                            vk::IndexType::eUint32);
        cmd.drawIndexed(36, 1, 0, 0, 0);

        cmd.endRendering();
        return EffectError::Success;
    });

    this->m_draw_image.to_transfer_src(this->m_command_pool);
    auto next_img = this->m_swapchain.next_image(
        this->m_handles, this->m_command_pool, this->m_frame);

    this->m_swapchain.copy_image_to_swapchain(this->m_draw_image.inner(),
                                              this->m_command_pool, next_img);

    this->m_command_pool.submit(this->m_handles);
    std::array<vk::Semaphore, 1> semaphore = {this->m_command_pool.semaphore()};
    this->m_swapchain.present(this->m_handles, semaphore, next_img);
    this->m_command_pool.reset_buffers(
        this->m_handles); // Hmm...figure out how to minimise waiting around
                          // here...multiple command pools, buffers etc! One per
                          // frame data
    ++this->m_frame;

    return EffectError::Success;
}

void Renderer::destroy() {
    this->m_toy_mesh.destroy(this->m_allocator);
    m_toy_mesh_two.destroy(m_allocator);
    this->m_command_pool.reset_buffers(
        this->m_handles); // Ensure semaphores etc aren't in use
    this->m_graphics_pipeline.destroy(this->m_handles);
    m_depth_image.destroy(m_handles, m_allocator);
    this->m_draw_image.destroy(this->m_handles, this->m_allocator);
    this->m_command_pool.destroy(this->m_handles);
    this->m_swapchain.destroy(this->m_handles);
    vmaDestroyAllocator(this->m_allocator);
    this->m_handles.destroy();
}
