#ifndef EFFECT_VULKAN_HANDLES_H
#define EFFECT_VULKAN_HANDLES_H

#include "VkBootstrap.h"
#include "queue.h"
#include "util_macros.h"
#include <SDL3/SDL.h>
#include <array>
#include <cstdint>
#include <string>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

typedef std::array<uint32_t, 3> APIVersion;

struct Instance {
    vk::Instance instance;
    vkb::Instance vkb_instance;
    vk::PhysicalDeviceVulkan11Features vulkan_11_features{};
    vk::PhysicalDeviceVulkan12Features vulkan_12_features{};
    vk::PhysicalDeviceVulkan13Features vulkan_13_features{};
    APIVersion api_version;
};

struct InstanceBuilder {
    SETTER(std::string, app_name, app_name)
    SETTER(bool, validation_layers, enable)
    SETTER(APIVersion, api_version, version)
    SETTER(vk::PhysicalDeviceVulkan11Features, vulkan_11_features, features)
    SETTER(vk::PhysicalDeviceVulkan12Features, vulkan_12_features, features)
    SETTER(vk::PhysicalDeviceVulkan13Features, vulkan_13_features, features)

    std::string app_name;
    bool validation_layers;
    APIVersion api_version;
    vk::PhysicalDeviceVulkan11Features vulkan_11_features{};
    vk::PhysicalDeviceVulkan12Features vulkan_12_features{};
    vk::PhysicalDeviceVulkan13Features vulkan_13_features{};

    Instance build();
};

struct VulkanHandles {
    vk::Device device;
    Instance instance;
    vk::DebugUtilsMessengerEXT debug_messenger;
    vk::PhysicalDevice physical_device;
    vk::SurfaceKHR surface;
    vkb::Device vkb_device;
    effect::Queue graphics_queue;

    void destroy();
};

class VulkanHandlesBuilder {
  public:
    SETTER(vk::SurfaceKHR, surface, surface)
    SETTER(Instance, instance, instance)

    vk::SurfaceKHR surface;
    Instance instance;

    VulkanHandles build();
};

} // namespace effect

#endif
