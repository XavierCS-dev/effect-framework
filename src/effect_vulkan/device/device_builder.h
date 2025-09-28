#ifndef EFFECT_VULKAN_DEVICE_BUILDER_H
#define EFFECT_VULKAN_DEVICE_BUILDER_H

#include "VkBootstrap.h"
#include "effect/util/util_macros.h"
#include "effect_vulkan/device/device.h"
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>
namespace effect::api::vulkan {

class DeviceBuilder {
  public:
    SETTER(vk::SurfaceKHR, surface, surface)
    Device build(const vkb::Instance& instance);

    vk::SurfaceKHR surface{};
};

} // namespace effect::api::vulkan

#endif
