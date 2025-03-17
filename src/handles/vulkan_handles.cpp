#include "vulkan_handles.h"
#include "VkBootstrap.h"
#include "queue.h"
#include <print>
#include <vulkan/vulkan.hpp>

using namespace effect;

Instance InstanceBuilder::build() {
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
    return Instance{
        .instance = instance,
        .vkb_instance = vkb_instance,
        .vulkan_11_features = this->vulkan_11_features,
        .vulkan_12_features = this->vulkan_12_features,
        .vulkan_13_features = this->vulkan_13_features,
        .api_version = this->api_version,
    };
}

VulkanHandles VulkanHandlesBuilder::build() {
    auto debug_messenger = this->instance.vkb_instance.debug_messenger;
    vkb::PhysicalDeviceSelector selector{this->instance.vkb_instance};
    auto vkb_physical_device_res =
        selector
            .set_minimum_version(this->instance.api_version.at(0),
                                 this->instance.api_version.at(1))
            .set_required_features_13(this->instance.vulkan_13_features)
            .set_required_features_12(this->instance.vulkan_12_features)
            .set_required_features_11(this->instance.vulkan_11_features)
            .set_surface(this->surface)
            .select();
    if (!vkb_physical_device_res.has_value()) {
        std::println("{}", vkb_physical_device_res.error().message());
        abort();
    }
    auto vkb_physical_device = vkb_physical_device_res.value();

    auto device_builder = vkb::DeviceBuilder{vkb_physical_device};
    auto vkb_device = device_builder.build().value();

    auto device = vkb_device.device;
    auto graphics_queue = QueueBuilder{}
                              .set_queue_type(vkb::QueueType::graphics)
                              .build(vkb_device);
    return VulkanHandles{.device = device,
                         .instance = this->instance,
                         .debug_messenger = debug_messenger,
                         .physical_device = vkb_physical_device.physical_device,
                         .surface = surface,
                         .vkb_device = vkb_device,
                         .graphics_queue = graphics_queue};
}

void VulkanHandles::destroy() {
    this->instance.instance.destroySurfaceKHR(this->surface);
    vkb::destroy_debug_utils_messenger(this->instance.instance,
                                       this->debug_messenger);
    this->device.destroy();
    this->instance.instance.destroy();
    this->device = nullptr;
    this->instance = {};
    this->physical_device = nullptr;
    this->vkb_device = {};
    this->debug_messenger = nullptr;
    this->graphics_queue = {};
    this->surface = nullptr;
}
