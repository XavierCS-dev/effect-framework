#ifndef EFFECT_VULKAN_DEVICE_BUILDER_H
#define EFFECT_VULKAN_DEVICE_BUILDER_H

#include "VkBootstrap.h"
#include "effect_renderer/util/util_macros.hpp"
#include "effect_vulkan/device/device.h"
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>
namespace effect::api::vulkan {

class DeviceBuilder {
  public:
    SETTER(vk::SurfaceKHR, surface, surface)
    SETTER(bool, disable_unified_memory_access, disable)
    Device build(const vkb::Instance& instance);

    vk::SurfaceKHR surface{};
    bool disable_unified_memory_access{};
};

} // namespace effect::api::vulkan

#endif
