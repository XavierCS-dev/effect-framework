#ifndef EFFECT_VULKAN_BARRIERS_HPP
#define EFFECT_VULKAN_BARRIERS_HPP

#include "effect_vulkan/image/image.hpp"
#include "vulkan/vulkan.hpp"
#include <optional>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::renderer::vulkan {

enum class BarrierType {
    eSwapchainUndefinedToDraw,
    eSwapchainDrawToPresent,
    eDrawImageDrawToLocalRead,
    eDrawImageUndefinedToDraw,
    eDepthImageUndefinedToDraw,
    eSwapchainUndefinedToPresent,

};

consteval vk::ImageSubresourceRange default_image_range() {
    return vk::ImageSubresourceRange{}
        .setAspectMask(vk::ImageAspectFlagBits::eColor)
        .setBaseMipLevel(0)
        .setLevelCount(1)
        .setBaseArrayLayer(0)
        .setLayerCount(1);
}

// Ever expanding arguments symptom of lack of control. A rendergraph is sorely
// needed
void insert_image_barrier(
    vk::CommandBuffer cmd, BarrierType type, vk::Image image,
    vk::ImageSubresourceRange subresource_range = default_image_range(),
    vk::DependencyFlags dependency_flags = {});

void insert_image_barrier_custom(
    vk::CommandBuffer cmd, vk::Image image, vk::ImageLayout src_layout,
    vk::ImageLayout dst_layout, vk::AccessFlags2 src_access,
    vk::AccessFlags2 dst_access, vk::PipelineStageFlags2 src_stage,
    vk::PipelineStageFlags2 dst_stage,
    vk::ImageSubresourceRange subresource_range,
    vk::DependencyFlagBits dependency_flags,
    uint32_t src_queue_family = vk::QueueFamilyIgnored,
    uint32_t dst_queue_family = vk::QueueFamilyIgnored);

} // namespace effect::renderer::vulkan

#endif
