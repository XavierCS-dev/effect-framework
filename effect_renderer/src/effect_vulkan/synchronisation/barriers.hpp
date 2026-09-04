#ifndef EFFECT_VULKAN_BARRIERS_HPP
#define EFFECT_VULKAN_BARRIERS_HPP

#include "effect_renderer/rendergraph/render_resource.hpp"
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

struct ImageBarrierDesc {
    ImageUsage src_usage{};
    ImageUsage dst_usage{};
    vk::ImageSubresourceRange subresource_range{};
    vk::DependencyFlags dependency_flags{};
    uint32_t src_queue_family{vk::QueueFamilyIgnored};
    uint32_t dst_queue_family{vk::QueueFamilyIgnored};
};

struct BufferBarrierDesc {
    BufferUsage src_usage{};
    BufferUsage dst_usage{};
    vk::DeviceSize buffer_size{vk::WholeSize};
    uint32_t src_queue_family{vk::QueueFamilyIgnored};
    uint32_t dst_queue_family{vk::QueueFamilyIgnored};
};

consteval vk::ImageSubresourceRange default_image_range() {
    return vk::ImageSubresourceRange{}
        .setAspectMask(vk::ImageAspectFlagBits::eColor)
        .setBaseMipLevel(0)
        .setLevelCount(1)
        .setBaseArrayLayer(0)
        .setLayerCount(1);
}

consteval ImageUsage swapchain_present_usage() {
    return ImageUsage{.layout = vk::ImageLayout::ePresentSrcKHR,
                      .stages =
                          vk::PipelineStageFlagBits2::eColorAttachmentOutput,
                      .access = {}};
}

// Ever expanding arguments symptom of lack of control. A rendergraph is sorely
// needed
void insert_image_barrier(
    vk::CommandBuffer cmd, BarrierType type, vk::Image image,
    vk::ImageSubresourceRange subresource_range = default_image_range(),
    vk::DependencyFlags dependency_flags = {});

void insert_image_barrier_custom(vk::CommandBuffer cmd, vk::Image image,
                                 ImageBarrierDesc barrier_desc);

void insert_buffer_barrier_custom(vk::CommandBuffer cmd, vk::Buffer buffer,
                                  BufferBarrierDesc barrier_desc);

} // namespace effect::renderer::vulkan

#endif
