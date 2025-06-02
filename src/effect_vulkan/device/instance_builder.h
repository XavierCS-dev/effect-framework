#ifndef EFFECT_VULKAN_INSTANCE_BUILDER_H
#define EFFECT_VULKAN_INSTANCE_BUILDER_H

#include "effect/util/util_macros.h"
#include "effect_vulkan/device/instance.h"
#include <cstdint>
#include <memory>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {

class InstanceBuilder {
  public:
    SETTER(vk::PhysicalDeviceVulkan11Features, vulkan_11_features, features)
    SETTER(vk::PhysicalDeviceVulkan12Features, vulkan_12_features, features)
    SETTER(vk::PhysicalDeviceVulkan13Features, vulkan_13_features, features)
    SETTER(vk::PhysicalDeviceVulkan14Features, vulkan_14_features, features)
    SETTER(std::array<uint32_t COMMA 3>, api_version, version)
    SETTER(std::string, app_name, name)
    SETTER(bool, debug_enable, enable)

    api::vulkan::Instance build();

    vk::PhysicalDeviceVulkan11Features vulkan_11_features{};
    vk::PhysicalDeviceVulkan12Features vulkan_12_features{};
    vk::PhysicalDeviceVulkan13Features vulkan_13_features{};
    vk::PhysicalDeviceVulkan14Features vulkan_14_features{};
    std::array<uint32_t, 3> api_version{};
    std::string app_name{};
    bool debug_enable{};
};

} // namespace effect::api::vulkan

#endif
