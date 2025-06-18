#ifndef EFFECT_VULKAN_INSTANCE_H
#define EFFECT_VULKAN_INSTANCE_H

#include "effect/descriptors/device_descriptors.h"
#include "effect/util/util_macros.h"
#include "effect_vulkan/device/device.h"
#include <VkBootstrap.h>
#include <array>
#include <cstdint>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {

class Instance {
  public:
    SETTER_PRIVATE(vk::SurfaceKHR, surface, surface)
    GETTER(instance)

    Instance(vk::Instance instance, vkb::Instance vkb_instance,
             vk::PhysicalDeviceVulkan11Features vulkan_11_features,
             vk::PhysicalDeviceVulkan12Features vulkan_12_features,
             vk::PhysicalDeviceVulkan13Features vulkan_13_features,
             vk::PhysicalDeviceVulkan14Features vulkan_14_features,
             std::array<uint32_t, 3> api_version)
        : m_instance{instance}, m_vkb_instance{vkb_instance},
          m_vulkan_11_features{vulkan_11_features},
          m_vulkan_12_features{vulkan_12_features},
          m_vulkan_13_features{vulkan_13_features},
          m_vulkan_14_features{vulkan_14_features}, m_api_version{api_version} {
    }

    Device create_device(DeviceDesc desc);
    void destroy();

  private:
    vk::Instance m_instance;
    vkb::Instance m_vkb_instance;
    vk::PhysicalDeviceVulkan11Features m_vulkan_11_features{};
    vk::PhysicalDeviceVulkan12Features m_vulkan_12_features{};
    vk::PhysicalDeviceVulkan13Features m_vulkan_13_features{};
    vk::PhysicalDeviceVulkan14Features m_vulkan_14_features{};
    std::array<uint32_t, 3> m_api_version{};
    std::optional<vk::SurfaceKHR> m_surface{};
};

} // namespace effect::api::vulkan

#endif
