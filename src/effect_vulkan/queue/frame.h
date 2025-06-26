#ifndef EFFECT_VULKAN_FRAME_H
#define EFFECT_VULKAN_FRAME_H

#include "effect/util/util_macros.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>
namespace effect::api::vulkan {

struct Frame {
    SETTER(vk::CommandPool, pool, pool)
    SETTER(vk::CommandBuffer, renderpass_cmd, buffer)
    SETTER(vk::Semaphore, timeline_semaphore, semaphore)
    SETTER(uint64_t, semaphore_target, target)

    vk::CommandPool pool{};
    vk::CommandBuffer renderpass_cmd{};
    vk::Semaphore timeline_semaphore{};
    uint64_t semaphore_target{};
};

} // namespace effect::api::vulkan

#endif
