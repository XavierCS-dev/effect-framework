#include "vulkan_handles.h"
#include "SDL3/SDL_vulkan.h"
#include "VkBootstrap.h"
#include "queue.h"
#include "queue_data.h"
#include <cstdint>
#include <print>
#include <vulkan/vulkan.hpp>

namespace effect {

VulkanHandlesBuilder& VulkanHandlesBuilder::set_app_name(std::string app_name) {
    this->app_name = app_name;
    return *this;
}

VulkanHandlesBuilder& VulkanHandlesBuilder::set_api_version(uint32_t major,
                                                            uint32_t minor,
                                                            uint32_t patch) {
    this->api_version = std::array{major, minor, patch};
    return *this;
}

VulkanHandlesBuilder& VulkanHandlesBuilder::set_window(SDL_Window* window) {
    this->window = window;
    return *this;
}

VulkanHandlesBuilder& VulkanHandlesBuilder::set_vulkan_11_features(
    vk::PhysicalDeviceVulkan11Features features) {
    this->vulkan_11_features = features;
    return *this;
}

VulkanHandlesBuilder& VulkanHandlesBuilder::set_vulkan_12_features(
    vk::PhysicalDeviceVulkan12Features features) {
    this->vulkan_12_features = features;
    return *this;
}

VulkanHandlesBuilder& VulkanHandlesBuilder::set_vulkan_13_features(
    vk::PhysicalDeviceVulkan13Features features) {
    this->vulkan_13_features = features;
    return *this;
}

VulkanHandlesBuilder&
VulkanHandlesBuilder::set_validation_layers(bool validation_layers) {
    this->validation_layers = validation_layers;
    return *this;
}

VulkanHandles VulkanHandlesBuilder::build() {
    if (this->window == nullptr) {
        std::println("window not initialised");
        abort();
    }
    auto vkb_instance = vkb::InstanceBuilder{}
                            .set_app_name(this->app_name.c_str())
                            .request_validation_layers(this->validation_layers)
                            .use_default_debug_messenger()
                            .require_api_version(this->api_version.at(0),
                                                 this->api_version.at(1),
                                                 this->api_version.at(2))
                            .build()
                            .value();

    auto instance = vkb_instance.instance;
    auto debug_messenger = vkb_instance.debug_messenger;
    VkSurfaceKHR surface_o;
    SDL_Vulkan_CreateSurface(this->window, instance, nullptr, &surface_o);

    auto surface = static_cast<vk::SurfaceKHR>(surface_o);
    vkb::PhysicalDeviceSelector selector{vkb_instance};

    auto vkb_physical_device =
        selector
            .set_minimum_version(this->api_version.at(0),
                                 this->api_version.at(1))
            .set_required_features_13(this->vulkan_13_features)
            .set_required_features_12(this->vulkan_12_features)
            .set_required_features_11(this->vulkan_11_features)
            .set_surface(surface)
            .select()
            .value();

    auto device_builder = vkb::DeviceBuilder{vkb_physical_device};
    auto vkb_device = device_builder.build().value();
    auto device = vkb_device.device;
    auto graphics_queue = QueueBuilder{}
                              .set_queue_type(vkb::QueueType::graphics)
                              .build(vkb_device);
    return VulkanHandles{.device = device,
                         .instance = instance,
                         .debug_messenger = debug_messenger,
                         .physical_device = vkb_physical_device.physical_device,
                         .surface = surface,
                         .vkb_device = vkb_device,
                         .graphics_queue = graphics_queue};
}

void VulkanHandles::destroy() {
    this->instance.destroySurfaceKHR(this->surface);
    this->instance.destroyDebugUtilsMessengerEXT(this->debug_messenger);
    this->device.destroy();
    this->instance.destroy();
    this->device = nullptr;
    this->instance = nullptr;
    this->physical_device = nullptr;
    this->vkb_device = {};
    this->debug_messenger = nullptr;
    this->graphics_queue = {};
    this->surface = nullptr;
}

} // namespace effect
