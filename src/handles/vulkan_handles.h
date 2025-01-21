#ifndef EFFECT_VULKAN_HANDLES_H
#define EFFECT_VULKAN_HANDLES_H

#include "VkBootstrap.h"
#include "queue.h"
#include "queue_data.h"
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

class VulkanHandlesBuilder {
  public:
    std::string app_name{"Effect Engine"};
    std::array<uint32_t, 3> api_version{1, 0, 0};
    vk::PhysicalDeviceVulkan11Features vulkan_11_features{};
    vk::PhysicalDeviceVulkan12Features vulkan_12_features{};
    vk::PhysicalDeviceVulkan13Features vulkan_13_features{};
    SDL_Window* window{nullptr};
    bool validation_layers{true};

    VulkanHandlesBuilder& set_app_name(std::string app_name);
    VulkanHandlesBuilder& set_api_version(uint32_t major, uint32_t minor,
                                          uint32_t patch);
    VulkanHandlesBuilder&
    set_vulkan_11_features(vk::PhysicalDeviceVulkan11Features features);
    VulkanHandlesBuilder&
    set_vulkan_12_features(vk::PhysicalDeviceVulkan12Features features);
    VulkanHandlesBuilder&
    set_vulkan_13_features(vk::PhysicalDeviceVulkan13Features features);
    VulkanHandlesBuilder& set_window(SDL_Window* window);
    VulkanHandlesBuilder& set_validation_layers(bool validation_layers);
    VulkanHandles build();
};

} // namespace effect

#endif
