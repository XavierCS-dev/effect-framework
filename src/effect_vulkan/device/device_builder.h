#ifndef EFFECT_VULKAN_DEVICE_BUILDER_H
#define EFFECT_VULKAN_DEVICE_BUILDER_H

#include "VkBootstrap.h"
#include "effect_vulkan/device/device.h"
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>
namespace effect::api::vulkan {

class DeviceBuilder {
  public:
    Device build(vkb::Instance& instance);

    vk::SurfaceKHR surface;
};

} // namespace effect::api::vulkan

#endif
