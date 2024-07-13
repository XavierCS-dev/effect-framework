#include "util.h"
#include "VkBootstrap.h"
#include "vk_init.h"
#include "vulkan/vulkan.hpp"
#include <print>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

namespace util {
void transition_image(vk::CommandBuffer command_buffer, vk::Image image,
                      vk::ImageLayout old_layout, vk::ImageLayout new_layout) {
    auto aspect_mask = (new_layout == vk::ImageLayout::eDepthAttachmentOptimal)
                           ? vk::ImageAspectFlagBits::eDepth
                           : vk::ImageAspectFlagBits::eColor;

    auto subresource_range = init::image_subresource_range(aspect_mask);
    auto image_barrier =
        vk::ImageMemoryBarrier2{}
            .setSrcStageMask(vk::PipelineStageFlagBits2::eAllCommands)
            .setSrcAccessMask(vk::AccessFlagBits2::eMemoryWrite)
            .setDstStageMask(vk::PipelineStageFlagBits2::eAllCommands)
            .setDstAccessMask(vk::AccessFlagBits2::eMemoryWrite |
                              vk::AccessFlagBits2::eMemoryRead)
            .setOldLayout(old_layout)
            .setNewLayout(new_layout)
            .setSubresourceRange(subresource_range)
            .setImage(image);
    auto dep_info = vk::DependencyInfo{}
                        .setImageMemoryBarrierCount(1)
                        .setImageMemoryBarriers(image_barrier);
    command_buffer.pipelineBarrier2(&dep_info);
}

void check_error(vk::Result result, std::string message) {
    if (result != vk::Result::eSuccess) {
        std::println("{}", message);
    }
}

} // namespace util

} // namespace effect
