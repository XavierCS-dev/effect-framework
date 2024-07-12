#ifndef EFFECT_ENGINE_BUILDER_H
#define EFFECT_ENGINE_BUILDER_H

#include "engine.h"
#include "physical_size.h"
#include <cstdint>
#include <string>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

class Engine2DBuilder {
  public:
    Engine2DBuilder &set_app_name(std::string app_name);
    Engine2DBuilder &
    set_vulkan_11_features(vk::PhysicalDeviceVulkan11Features features);
    Engine2DBuilder &
    set_vulkan_12_features(vk::PhysicalDeviceVulkan12Features features);
    Engine2DBuilder &
    set_vulkan_13_features(vk::PhysicalDeviceVulkan13Features features);
    Engine2DBuilder &set_validation_layers(bool enabled);
    Engine2DBuilder &set_window_dimensions(PhysicalSize dimensions);
    Engine2DBuilder &set_present_mode(vk::PresentModeKHR present_mode);
    Engine2D build();

  private:
    // Always at least Vulkan 1.3, so it is not an option here
    std::string app_name{"Effect Engine"};
    vk::PhysicalDeviceVulkan11Features vulkan_11_features{};
    vk::PhysicalDeviceVulkan12Features vulkan_12_features{};
    vk::PhysicalDeviceVulkan13Features vulkan_13_features{};
    bool validation_layers{true};
    PhysicalSize window_dimensions{800, 600};
    vk::PresentModeKHR present_mode{vk::PresentModeKHR::eFifo};
};

} // namespace effect

#endif
