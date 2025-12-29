#include "effect/debug/logger.h"
#include "effect_vulkan/synchronisation/barriers.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

void depth_image_undefined_to_draw(vk::CommandBuffer cmd, vk::Image image) {
#ifndef NDEBUG
    if (image == nullptr) {
        effect::log_err("Received nullptr image!",
                        std::source_location::current(), true);
    }
#endif
    auto subresource_range = vk::ImageSubresourceRange{}
                                 .setAspectMask(vk::ImageAspectFlagBits::eDepth)
                                 .setBaseMipLevel(0)
                                 .setLevelCount(1)
                                 .setBaseArrayLayer(0)
                                 .setLayerCount(1);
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
            .setSubresourceRange(subresource_range);
    auto dependency_info =
        vk::DependencyInfo{}.setImageMemoryBarriers(image_barrier);
    cmd.pipelineBarrier2(dependency_info);
}

void draw_image_undefined_to_draw(vk::CommandBuffer cmd, vk::Image image) {
#ifndef NDEBUG
    if (image == nullptr) {
        effect::log_err("Received nullptr image!",
                        std::source_location::current(), true);
    }
#endif
    auto subresource_range = vk::ImageSubresourceRange{}
                                 .setAspectMask(vk::ImageAspectFlagBits::eColor)
                                 .setBaseMipLevel(0)
                                 .setLevelCount(1)
                                 .setBaseArrayLayer(0)
                                 .setLayerCount(1);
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
            .setSubresourceRange(subresource_range);
    auto dependency_info =
        vk::DependencyInfo{}.setImageMemoryBarriers(image_barrier);
    cmd.pipelineBarrier2(dependency_info);
}

void draw_image_draw_to_local_read(vk::CommandBuffer cmd, vk::Image image) {
#ifndef NDEBUG
    if (image == nullptr) {
        effect::log_err("Received nullptr image!",
                        std::source_location::current(), true);
    }
#endif

    auto subresource_range = vk::ImageSubresourceRange{}
                                 .setAspectMask(vk::ImageAspectFlagBits::eColor)
                                 .setBaseMipLevel(0)
                                 .setLevelCount(1)
                                 .setBaseArrayLayer(0)
                                 .setLayerCount(1);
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
            .setSubresourceRange(subresource_range);
    auto dependency_info =
        vk::DependencyInfo{}
            .setImageMemoryBarriers(image_barrier)
            .setDependencyFlags(vk::DependencyFlagBits::eByRegion);
    cmd.pipelineBarrier2(dependency_info);
}

void swapchain_undefined_to_draw(vk::CommandBuffer cmd, vk::Image image) {
#ifndef NDEBUG
    if (image == nullptr) {
        effect::log_err("Received nullptr image!",
                        std::source_location::current(), true);
    }
#endif

    auto subresource_range = vk::ImageSubresourceRange{}
                                 .setAspectMask(vk::ImageAspectFlagBits::eColor)
                                 .setBaseMipLevel(0)
                                 .setLevelCount(1)
                                 .setBaseArrayLayer(0)
                                 .setLayerCount(1);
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
            .setSubresourceRange(subresource_range);
    auto dependency_info =
        vk::DependencyInfo{}.setImageMemoryBarriers(image_barrier);
    cmd.pipelineBarrier2(dependency_info);
}

void swapchain_draw_to_present(vk::CommandBuffer cmd, vk::Image image) {
#ifndef NDEBUG
    if (image == nullptr) {
        effect::log_err("Received nullptr image!",
                        std::source_location::current(), true);
    }
#endif

    auto subresource_range = vk::ImageSubresourceRange{}
                                 .setAspectMask(vk::ImageAspectFlagBits::eColor)
                                 .setBaseMipLevel(0)
                                 .setLevelCount(1)
                                 .setBaseArrayLayer(0)
                                 .setLayerCount(1);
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
            .setSubresourceRange(subresource_range);
    auto dependency_info =
        vk::DependencyInfo{}.setImageMemoryBarriers(image_barrier);
    cmd.pipelineBarrier2(dependency_info);
}

void effect::api::vulkan::insert_barrier(vk::CommandBuffer cmd,
                                         BarrierType type, vk::Image image) {
    switch (type) {
    case BarrierType::eSwapchainUndefinedToDraw:
        swapchain_undefined_to_draw(cmd, image);
        break;
    case BarrierType::eSwapchainDrawToPresent:
        swapchain_draw_to_present(cmd, image);
        break;
    case BarrierType::eDrawImageUndefinedToDraw:
        draw_image_undefined_to_draw(cmd, image);
        break;
    case BarrierType::eDrawImageDrawToLocalRead:
        draw_image_draw_to_local_read(cmd, image);
        break;
    case ::BarrierType::eDepthImageUndefinedToDraw:
        depth_image_undefined_to_draw(cmd, image);
    };
}
