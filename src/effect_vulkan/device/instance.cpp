#include "effect_vulkan/device/instance.h"
#include "VkBootstrap.h"
#include "effect/descriptors/device_descriptors.h"
#include "effect_vulkan/device/device.h"
#include <print>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

void Instance::destroy() {
    if (!m_surface.has_value()) {
        std::println("EFFECT VULKAN: SURFACE IS MISSING");
    } else {
        m_instance.destroySurfaceKHR(m_surface.value());
    }
    vkb::destroy_instance(m_vkb_instance);
}

Device Instance::create_device(effect::DeviceDesc desc) {
    auto _ = desc;
    if (!m_surface.has_value()) {
        std::println("Attemped to create Vulkan device without setting an "
                     "instance surface!");
    }

    vkb::PhysicalDeviceSelector selector{m_vkb_instance};
    auto local_read = vk::PhysicalDeviceDynamicRenderingLocalReadFeatures{}
                          .setDynamicRenderingLocalRead(true);
    auto vkb_physical_device_res =
        selector.set_minimum_version(m_api_version.at(0), m_api_version.at(1))
            .set_required_features_13(m_vulkan_13_features)
            .set_required_features_12(m_vulkan_12_features)
            .set_required_features_11(m_vulkan_11_features)
            .set_surface(m_surface.value())
            .add_required_extension_features(local_read)
            .select();
    if (!vkb_physical_device_res.has_value()) {
        std::println("{}", vkb_physical_device_res.error().message());
        abort();
    }
    auto vkb_physical_device = vkb_physical_device_res.value();

    auto device_builder = vkb::DeviceBuilder{vkb_physical_device};
    auto vkb_device = device_builder.build().value();
    auto device = vkb_device.device;
    auto allocator_info = VmaAllocatorCreateInfo{};
    allocator_info.device = device;
    allocator_info.physicalDevice = vkb_device.physical_device;
    allocator_info.instance = m_instance;
    allocator_info.flags = VMA_ALLOCATOR_CREATE_BUFFER_DEVICE_ADDRESS_BIT;
    /*
    allocator_info.flags = VmaAllocatorCreateFlagBits::
        VMA_ALLOCATOR_CREATE_KHR_DEDICATED_ALLOCATION_BIT;
        */
    VmaAllocator allocator{};
    vmaCreateAllocator(&allocator_info, &allocator);
    auto descriptor_pool = DescriptorPoolBuilder{}.build(device);

    return Device{
        device,    vkb_physical_device.physical_device, vkb_device,
        allocator, std::move(m_surface.value()),        descriptor_pool};
}
