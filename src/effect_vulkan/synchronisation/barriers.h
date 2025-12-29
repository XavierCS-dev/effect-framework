#ifndef EFFECT_VULKAN_BARRIERS_H
#define EFFECT_VULKAN_BARRIERS_H

#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {

enum class BarrierType {
    eSwapchainUndefinedToDraw,
    eSwapchainDrawToPresent,
    eDrawImageDrawToLocalRead,
    eDrawImageUndefinedToDraw,
    eDepthImageUndefinedToDraw,
};

void insert_barrier(vk::CommandBuffer cmd, BarrierType type,
                    vk::Image image = nullptr);

} // namespace effect::api::vulkan

#endif
