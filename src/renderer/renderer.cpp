#include "renderer.h"
#include "effect_debug.h"
#include "image_descriptors.h"
#include "image_writer.h"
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

    auto colour_attachment = vk::RenderingAttachmentInfo{}
                                 .setImageLayout(this->m_draw_image.layout())
                                 .setImageView(this->m_draw_image.image_view())
                                 .setLoadOp(vk::AttachmentLoadOp::eLoad)
                                 .setStoreOp(vk::AttachmentStoreOp::eStore);
    auto rendering_info =
        vk::RenderingInfo{}
            .setRenderArea(vk::Rect2D{}.setOffset({}).setExtent(
                {this->m_draw_image.extent().width,
                 this->m_draw_image.extent().height}))
            .setLayerCount(1)
            .setColorAttachmentCount(1)
            .setColorAttachments(colour_attachment);
    auto viewport = vk::Viewport{}
                        .setX(0)
                        .setY(0)
                        .setWidth(this->m_draw_image.extent().width)
                        .setHeight(this->m_draw_image.extent().height)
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
        cmd.draw(3, 1, 0, 0);
        cmd.endRendering();
        return EffectError::Success;
    });

    this->m_draw_image.to_transfer_src(this->m_command_pool);
    auto next_img = this->m_swapchain.next_image(
        this->m_handles, this->m_command_pool, this->m_frame);

    this->m_swapchain.to_transfer_dst(this->m_command_pool, next_img);
    // BLIT IMAGE TO IMAGE
    std::vector<vk::ImageBlit2> regions{
        vk::ImageBlit2{}
            .setSrcOffsets(
                {vk::Offset3D{},
                 vk::Offset3D{
                     static_cast<int32_t>(this->m_swapchain.extent().width),
                     static_cast<int32_t>(this->m_swapchain.extent().height),
                     1}})
            .setSrcSubresource(
                vk::ImageSubresourceLayers{}
                    .setAspectMask(vk::ImageAspectFlagBits::eColor)
                    .setBaseArrayLayer(0)
                    .setLayerCount(1)
                    .setMipLevel(0))
            .setDstOffsets(
                {vk::Offset3D{},
                 vk::Offset3D{
                     static_cast<int32_t>(this->m_draw_image.extent().width),
                     static_cast<int32_t>(this->m_draw_image.extent().height),
                     1}})
            .setDstSubresource(
                vk::ImageSubresourceLayers{}
                    .setAspectMask(vk::ImageAspectFlagBits::eColor)
                    .setBaseArrayLayer(0)
                    .setLayerCount(1)
                    .setMipLevel(0))};
    auto blit_info = ImageBlitDescriptor{}
                         .set_src(this->m_draw_image.image())
                         .set_src_layout(this->m_draw_image.layout())
                         .set_dst_layout(vk::ImageLayout::eTransferDstOptimal)
                         .set_dst(this->m_swapchain.images(next_img))
                         .set_filter(vk::Filter::eNearest)
                         .set_regions(regions);
    ImageWriter::blit(blit_info, this->m_command_pool);

    this->m_swapchain.to_present(this->m_command_pool, next_img);

    this->m_command_pool.submit(this->m_handles);
    std::array<vk::Semaphore, 1> semaphore = {this->m_command_pool.semaphore()};
    this->m_swapchain.present(this->m_handles, semaphore, next_img);
    this->m_command_pool.reset_buffers(this->m_handles);
    ++this->m_frame;

    return EffectError::Success;
}

void Renderer::destroy() {
    this->m_command_pool.reset_buffers(
        this->m_handles); // Ensure semaphores etc aren't in use
    this->m_graphics_pipeline.destroy(this->m_handles);
    this->m_draw_image.destroy(this->m_handles, this->m_allocator);
    this->m_command_pool.destroy(this->m_handles);
    this->m_swapchain.destroy(this->m_handles);
    this->m_handles.destroy();
}
