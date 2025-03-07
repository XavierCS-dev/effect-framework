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

struct VulkanHandles {
    vk::Device device;
    vk::Instance instance;
    vk::DebugUtilsMessengerEXT debug_messenger;
    vk::PhysicalDevice physical_device;
    vk::SurfaceKHR surface;
    vkb::Device vkb_device;
    effect::Queue graphics_queue;

    void destroy();
};

typedef std::array<uint32_t, 3> APIVersion;

class VulkanHandlesBuilder {
  public:
    SETTER(std::string, app_name, name)
    SETTER(effect::APIVersion, api_version, api_version)
    SETTER(vk::PhysicalDeviceVulkan11Features, vulkan_11_features, features)
    SETTER(vk::PhysicalDeviceVulkan12Features, vulkan_12_features, features)
    SETTER(vk::PhysicalDeviceVulkan13Features, vulkan_13_features, features)
    SETTER(bool, validation_layers, enable_validation_layers)

    std::string app_name{"Effect Engine"};
    std::array<uint32_t, 3> api_version{1, 0, 0};
    vk::PhysicalDeviceVulkan11Features vulkan_11_features{};
    vk::PhysicalDeviceVulkan12Features vulkan_12_features{};
    vk::PhysicalDeviceVulkan13Features vulkan_13_features{};
    bool validation_layers{true};
    vk::SurfaceKHR surface;

    VulkanHandles build();
};

} // namespace effect

#endif
