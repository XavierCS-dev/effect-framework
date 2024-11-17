#ifndef EFFECT_UTIL_INIT_H
#define EFFECT_UTIL_INIT_H

#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

namespace init {

vk::CommandPoolCreateInfo
command_pool_create_info(uint32_t queue_family_index,
                         vk::CommandPoolCreateFlags flags);

vk::CommandBufferAllocateInfo
command_buffer_allocate_info(vk::CommandPool command_pool, uint32_t count);

vk::ImageSubresourceRange
image_subresource_range(vk::ImageAspectFlags aspect_mask);

vk::SemaphoreSubmitInfo
semaphore_submit_info(vk::PipelineStageFlags2 stage_mask,
                      vk::Semaphore semaphore);

vk::CommandBufferSubmitInfo
command_buffer_submit_info(vk::CommandBuffer command_buffer);

vk::SubmitInfo2 submit_info(vk::CommandBufferSubmitInfo *cmd,
                            vk::SemaphoreSubmitInfo *signal_semaphore_info,
                            vk::SemaphoreSubmitInfo *wait_semaphore_info);

vk::ImageCreateInfo image_create_info(vk::Format format, vk::Extent3D extent,
                                      vk::ImageUsageFlags flags);

vk::ImageViewCreateInfo imageview_create_info(vk::Format format,
                                              vk::Image image,
                                              vk::ImageAspectFlags flags);

vk::RenderingAttachmentInfo attachment_info(vk::ImageView image_view,
                                            vk::ClearValue *clear,
                                            vk::ImageLayout layout);

vk::RenderingInfo rendering_info(vk::Extent2D render_extent,
                                 vk::RenderingAttachmentInfo *colour_attachment,
                                 vk::RenderingAttachmentInfo *depth_attachment);

} // namespace init

} // namespace effect

#endif
