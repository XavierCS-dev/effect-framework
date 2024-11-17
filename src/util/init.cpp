#include "init.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

namespace init {

vk::CommandPoolCreateInfo
command_pool_create_info(uint32_t queue_family_index,
                         vk::CommandPoolCreateFlags flags) {
    return vk::CommandPoolCreateInfo{}
        .setQueueFamilyIndex(queue_family_index)
        .setFlags(flags);
}

vk::CommandBufferAllocateInfo
command_buffer_allocate_info(vk::CommandPool command_pool, uint32_t count) {
    return vk::CommandBufferAllocateInfo{}
        .setCommandPool(command_pool)
        .setCommandBufferCount(count)
        .setLevel(vk::CommandBufferLevel::ePrimary);
}

vk::ImageSubresourceRange
image_subresource_range(vk::ImageAspectFlags aspect_mask) {
    return vk::ImageSubresourceRange{}
        .setAspectMask(aspect_mask)
        .setBaseMipLevel(0)
        .setLevelCount(vk::RemainingMipLevels)
        .setBaseArrayLayer(0)
        .setLayerCount(vk::RemainingArrayLayers);
}

vk::SemaphoreSubmitInfo
semaphore_submit_info(vk::PipelineStageFlags2 stage_mask,
                      vk::Semaphore semaphore) {
    return vk::SemaphoreSubmitInfo{}
        .setSemaphore(semaphore)
        .setStageMask(stage_mask)
        .setDeviceIndex(0)
        .setValue(1);
}

vk::CommandBufferSubmitInfo
command_buffer_submit_info(vk::CommandBuffer command_buffer) {
    return vk::CommandBufferSubmitInfo{}
        .setCommandBuffer(command_buffer)
        .setDeviceMask(0);
}

// Change this to allow submission of multiple command buffers
vk::SubmitInfo2 submit_info(vk::CommandBufferSubmitInfo *cmd,
                            vk::SemaphoreSubmitInfo *signal_semaphore_info,
                            vk::SemaphoreSubmitInfo *wait_semaphore_info) {
    auto wait_semaphore_info_count = wait_semaphore_info == nullptr ? 0 : 1;
    auto signal_semaphore_info_count = signal_semaphore_info == nullptr ? 0 : 1;
    return vk::SubmitInfo2{}
        .setWaitSemaphoreInfoCount(wait_semaphore_info_count)
        .setPWaitSemaphoreInfos(wait_semaphore_info)
        .setSignalSemaphoreInfoCount(signal_semaphore_info_count)
        .setPSignalSemaphoreInfos(signal_semaphore_info)
        .setCommandBufferInfoCount(1)
        .setPCommandBufferInfos(cmd);
}

vk::ImageCreateInfo image_create_info(vk::Format format, vk::Extent3D extent,
                                      vk::ImageUsageFlags flags) {
    return vk::ImageCreateInfo{}
        .setFormat(format)
        .setExtent(extent)
        .setUsage(flags)
        .setImageType(vk::ImageType::e2D)
        .setMipLevels(1)
        .setArrayLayers(1)
        .setSamples(vk::SampleCountFlagBits::e1)
        .setTiling(vk::ImageTiling::eOptimal);
}

vk::ImageViewCreateInfo imageview_create_info(vk::Format format,
                                              vk::Image image,
                                              vk::ImageAspectFlags flags) {
    return vk::ImageViewCreateInfo{}
        .setFormat(format)
        .setImage(image)
        .setViewType(vk::ImageViewType::e2D)
        .setSubresourceRange(vk::ImageSubresourceRange{}
                                 .setAspectMask(flags)
                                 .setBaseMipLevel(0)
                                 .setLevelCount(1)
                                 .setBaseArrayLayer(0)
                                 .setLayerCount(1));
}

vk::RenderingAttachmentInfo attachment_info(vk::ImageView image_view,
                                            vk::ClearValue *clear,
                                            vk::ImageLayout layout) {
    auto colour_attachment = vk::RenderingAttachmentInfo{}
                                 .setImageView(image_view)
                                 .setImageLayout(layout)
                                 .setLoadOp(clear ? vk::AttachmentLoadOp::eClear
                                                  : vk::AttachmentLoadOp::eLoad)
                                 .setStoreOp(vk::AttachmentStoreOp::eStore);
    if (clear)
        colour_attachment.clearValue = *clear;
    return colour_attachment;
}

vk::RenderingInfo
rendering_info(vk::Extent2D render_extent,
               vk::RenderingAttachmentInfo *colour_attachment,
               vk::RenderingAttachmentInfo *depth_attachment) {
    return vk::RenderingInfo{}
        .setRenderArea({vk::Offset2D{0, 0}, render_extent})
        .setLayerCount(1)
        .setColorAttachmentCount(1)
        .setPColorAttachments(colour_attachment)
        .setPDepthAttachment(depth_attachment);
}

} // namespace init

} // namespace effect
