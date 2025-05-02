#ifndef EFFECT_VULKAN_INSTANCE_H
#define EFFECT_VULKAN_INSTANCE_H

#include <VkBootstrap.h>
#include <array>
#include <cstdint>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {

class Instance {
  public:
    Instance(vk::Instance instance, vkb::Instance vkb_instance,
             vk::PhysicalDeviceVulkan11Features vulkan_11_features,
             vk::PhysicalDeviceVulkan12Features vulkan_12_features,
             vk::PhysicalDeviceVulkan13Features vulkan_13_features,
             vk::PhysicalDeviceVulkan14Features vulkan_14_features,
             std::array<uint32_t, 3> api_version)
        : instance{instance}, vkb_instance{vkb_instance},
          vulkan_11_features{vulkan_11_features},
          vulkan_12_features{vulkan_12_features},
          vulkan_13_features{vulkan_13_features},
          vulkan_14_features{vulkan_14_features}, api_version{api_version} {}

    void destroy();

  private:
    vk::Instance instance;
    vkb::Instance vkb_instance;
    vk::PhysicalDeviceVulkan11Features vulkan_11_features{};
    vk::PhysicalDeviceVulkan12Features vulkan_12_features{};
    vk::PhysicalDeviceVulkan13Features vulkan_13_features{};
    vk::PhysicalDeviceVulkan14Features vulkan_14_features{};
    std::array<uint32_t, 3> api_version{};
};

} // namespace effect::api::vulkan

#endif
