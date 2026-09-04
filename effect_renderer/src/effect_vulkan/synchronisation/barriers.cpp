#include "effect_vulkan/synchronisation/barriers.hpp"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::renderer::vulkan;

void depth_image_undefined_to_draw(vk::CommandBuffer cmd, vk::Image image,
                                   vk::ImageSubresourceRange range,
                                   vk::DependencyFlags depedency_flags) {
    auto image_barrier =
        vk::ImageMemoryBarrier2{}
            .setSrcStageMask(vk::PipelineStageFlagBits2::eLateFragmentTests)
            .setSrcAccessMask(vk::AccessFlagBits2::eDepthStencilAttachmentWrite)
            .setDstStageMask(vk::PipelineStageFlagBits2::eEarlyFragmentTests |
                             vk::PipelineStageFlagBits2::eLateFragmentTests)
            .setDstAccessMask(vk::AccessFlagBits2::eDepthStencilAttachmentRead |
                              vk::AccessFlagBits2::eDepthStencilAttachmentWrite)
            .setOldLayout(vk::ImageLayout::eUndefined)
            .setNewLayout(vk::ImageLayout::eDepthAttachmentOptimal)
            .setSrcQueueFamilyIndex(vk::QueueFamilyIgnored)
            .setDstQueueFamilyIndex(vk::QueueFamilyIgnored)
            .setImage(image)
            .setSubresourceRange(range);
    auto dependency_info = vk::DependencyInfo{}
                               .setImageMemoryBarriers(image_barrier)
                               .setDependencyFlags(depedency_flags);
    cmd.pipelineBarrier2(dependency_info);
}

void draw_image_undefined_to_draw(vk::CommandBuffer cmd, vk::Image image,
                                  vk::ImageSubresourceRange range,
                                  vk::DependencyFlags dependency_flags) {
    auto image_barrier =
        vk::ImageMemoryBarrier2{}
            .setSrcStageMask({})
            .setSrcAccessMask({})
            .setDstStageMask(vk::PipelineStageFlagBits2::eColorAttachmentOutput)
            .setDstAccessMask(vk::AccessFlagBits2::eColorAttachmentWrite)
            .setOldLayout(vk::ImageLayout::eUndefined)
            .setNewLayout(vk::ImageLayout::eColorAttachmentOptimal)
            .setSrcQueueFamilyIndex(vk::QueueFamilyIgnored)
            .setDstQueueFamilyIndex(vk::QueueFamilyIgnored)
            .setImage(image)
            .setSubresourceRange(range);
    auto dependency_info = vk::DependencyInfo{}
                               .setImageMemoryBarriers(image_barrier)
                               .setDependencyFlags(dependency_flags);
    cmd.pipelineBarrier2(dependency_info);
}

void draw_image_draw_to_local_read(vk::CommandBuffer cmd, vk::Image image,
                                   vk::ImageSubresourceRange range,
                                   vk::DependencyFlags dependency_flags) {
    auto image_barrier =
        vk::ImageMemoryBarrier2{}
            .setSrcStageMask(vk::PipelineStageFlagBits2::eColorAttachmentOutput)
            .setSrcAccessMask(vk::AccessFlagBits2::eColorAttachmentWrite)
            .setDstStageMask(vk::PipelineStageFlagBits2::eFragmentShader)
            .setDstAccessMask(vk::AccessFlagBits2::eShaderStorageRead)
            .setOldLayout(vk::ImageLayout::eColorAttachmentOptimal)
            .setNewLayout(vk::ImageLayout::eRenderingLocalRead)
            .setSrcQueueFamilyIndex(vk::QueueFamilyIgnored)
            .setDstQueueFamilyIndex(vk::QueueFamilyIgnored)
            .setImage(image)
            .setSubresourceRange(range);
    auto dependency_info = vk::DependencyInfo{}
                               .setImageMemoryBarriers(image_barrier)
                               .setDependencyFlags(dependency_flags);
    cmd.pipelineBarrier2(dependency_info);
}

void swapchain_undefined_to_draw(vk::CommandBuffer cmd, vk::Image image,
                                 vk::ImageSubresourceRange range,
                                 vk::DependencyFlags dependency_flags) {
    auto image_barrier =
        vk::ImageMemoryBarrier2{}
            .setSrcStageMask(vk::PipelineStageFlagBits2::eColorAttachmentOutput)
            .setSrcAccessMask({})
            .setDstStageMask(vk::PipelineStageFlagBits2::eColorAttachmentOutput)
            .setDstAccessMask(vk::AccessFlagBits2::eColorAttachmentWrite)
            .setOldLayout(vk::ImageLayout::eUndefined)
            .setNewLayout(vk::ImageLayout::eColorAttachmentOptimal)
            .setSrcQueueFamilyIndex(vk::QueueFamilyIgnored)
            .setDstQueueFamilyIndex(vk::QueueFamilyIgnored)
            .setImage(image)
            .setSubresourceRange(range);
    auto dependency_info = vk::DependencyInfo{}
                               .setImageMemoryBarriers(image_barrier)
                               .setDependencyFlags(dependency_flags);
    cmd.pipelineBarrier2(dependency_info);
}

void swapchain_draw_to_present(vk::CommandBuffer cmd, vk::Image image,
                               vk::ImageSubresourceRange range,
                               vk::DependencyFlags dependency_flags) {
    auto image_barrier =
        vk::ImageMemoryBarrier2{}
            .setSrcStageMask(vk::PipelineStageFlagBits2::eColorAttachmentOutput)
            .setSrcAccessMask(vk::AccessFlagBits2::eColorAttachmentWrite)
            .setDstStageMask(vk::PipelineStageFlagBits2::eColorAttachmentOutput)
            .setDstAccessMask({})
            .setOldLayout(vk::ImageLayout::eColorAttachmentOptimal)
            .setNewLayout(vk::ImageLayout::ePresentSrcKHR)
            .setSrcQueueFamilyIndex(vk::QueueFamilyIgnored)
            .setDstQueueFamilyIndex(vk::QueueFamilyIgnored)
            .setImage(image)
            .setSubresourceRange(range);
    auto dependency_info = vk::DependencyInfo{}
                               .setImageMemoryBarriers(image_barrier)
                               .setDependencyFlags(dependency_flags);
    cmd.pipelineBarrier2(dependency_info);
}

void swapchain_undefined_to_present(vk::CommandBuffer cmd, vk::Image image,
                                    vk::ImageSubresourceRange range,
                                    vk::DependencyFlags dependency_flags) {
    auto image_barrier =
        vk::ImageMemoryBarrier2{}
            .setSrcStageMask(vk::PipelineStageFlagBits2::eColorAttachmentOutput)
            .setSrcAccessMask({})
            .setDstStageMask(vk::PipelineStageFlagBits2::eColorAttachmentOutput)
            .setDstAccessMask({})
            .setOldLayout(vk::ImageLayout::eUndefined)
            .setNewLayout(vk::ImageLayout::ePresentSrcKHR)
            .setSrcQueueFamilyIndex(vk::QueueFamilyIgnored)
            .setDstQueueFamilyIndex(vk::QueueFamilyIgnored)
            .setImage(image)
            .setSubresourceRange(range);
    auto dependency_info = vk::DependencyInfo{}
                               .setImageMemoryBarriers(image_barrier)
                               .setDependencyFlags(dependency_flags);
    cmd.pipelineBarrier2(dependency_info);
}

void effect::renderer::vulkan::insert_image_barrier(
    vk::CommandBuffer cmd, BarrierType type, vk::Image image,
    vk::ImageSubresourceRange subresource_range,
    [[maybe_unused]] vk::DependencyFlags dependency_flags) {
#ifndef NDEBUG
    if (image == nullptr) {
        effect::log_err("Attempted to insert image barrier with nullptr image!",
                        std::source_location::current(), true);
    }
#endif
    switch (type) {
    case BarrierType::eSwapchainUndefinedToDraw:
        swapchain_undefined_to_draw(cmd, image, subresource_range,
                                    dependency_flags);
        break;
    case BarrierType::eSwapchainDrawToPresent:
        swapchain_draw_to_present(cmd, image, subresource_range,
                                  dependency_flags);
        break;
    case BarrierType::eDrawImageUndefinedToDraw:
        draw_image_undefined_to_draw(cmd, image, subresource_range,
                                     dependency_flags);
        break;
    case BarrierType::eDrawImageDrawToLocalRead:
        draw_image_draw_to_local_read(cmd, image, subresource_range,
                                      dependency_flags);
        break;
    case BarrierType::eDepthImageUndefinedToDraw:
        depth_image_undefined_to_draw(cmd, image, subresource_range,
                                      dependency_flags);
        break;
    case BarrierType::eSwapchainUndefinedToPresent:
        swapchain_undefined_to_present(cmd, image, subresource_range,
                                       dependency_flags);
        break;
    };
}

void effect::renderer::vulkan::insert_image_barrier_custom(
    vk::CommandBuffer cmd, vk::Image image, ImageBarrierDesc barrier_desc) {
    auto barrier = vk::ImageMemoryBarrier2{}
                       .setImage(image)
                       .setOldLayout(barrier_desc.src_usage.layout)
                       .setNewLayout(barrier_desc.dst_usage.layout)
                       .setSrcAccessMask(barrier_desc.src_usage.access)
                       .setDstAccessMask(barrier_desc.dst_usage.access)
                       .setSrcStageMask(barrier_desc.src_usage.stages)
                       .setDstStageMask(barrier_desc.dst_usage.stages)
                       .setSubresourceRange(barrier_desc.subresource_range)
                       .setSrcQueueFamilyIndex(barrier_desc.src_queue_family)
                       .setDstQueueFamilyIndex(barrier_desc.dst_queue_family);
    cmd.pipelineBarrier2(
        vk::DependencyInfo{}.setImageMemoryBarriers(barrier).setDependencyFlags(
            barrier_desc.dependency_flags));
}

void effect::renderer::vulkan::insert_buffer_barrier_custom(
    vk::CommandBuffer cmd, vk::Buffer buffer, BufferBarrierDesc barrier_desc) {
    auto barrier = vk::BufferMemoryBarrier2{}
                       .setBuffer(buffer)
                       .setSize(barrier_desc.buffer_size)
                       .setSrcAccessMask(barrier_desc.src_usage.access)
                       .setSrcStageMask(barrier_desc.src_usage.stages)
                       .setDstAccessMask(barrier_desc.dst_usage.access)
                       .setDstStageMask(barrier_desc.dst_usage.stages)
                       .setSrcQueueFamilyIndex(barrier_desc.src_queue_family)
                       .setDstQueueFamilyIndex(barrier_desc.dst_queue_family);
    cmd.pipelineBarrier2(
        vk::DependencyInfo{}.setDependencyFlags({}).setBufferMemoryBarriers(
            barrier));
}
