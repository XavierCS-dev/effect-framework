#include "VkBootstrap.h"
#include "effect/debug/logger.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/device/device_builder.h"
#include "effect_vulkan/util/util.h"
#include "vk_mem_alloc.h"
#include <source_location>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

Device DeviceBuilder::build(const vkb::Instance& instance) {
    vkb::PhysicalDeviceSelector selector{instance};
    auto features =
        vk::PhysicalDeviceFeatures{}.setLogicOp(true).setSamplerAnisotropy(
            true);
    auto features11 =
        vk::PhysicalDeviceVulkan11Features{}.setShaderDrawParameters(true);
    auto features12 = vk::PhysicalDeviceVulkan12Features{}
                          .setBufferDeviceAddress(true)
                          .setTimelineSemaphore(true)
                          .setDescriptorIndexing(true)
                          .setDescriptorBindingSampledImageUpdateAfterBind(true)
                          .setShaderSampledImageArrayNonUniformIndexing(true)
                          .setDescriptorBindingPartiallyBound(true)
                          .setRuntimeDescriptorArray(true);
    auto features13 = vk::PhysicalDeviceVulkan13Features{}
                          .setSynchronization2(true)
                          .setDynamicRendering(true);
    auto features14 =
        vk::PhysicalDeviceVulkan14Features{}.setDynamicRenderingLocalRead(true);
    auto r_physical_device = selector.set_surface(surface)
                                 .set_minimum_version(1, 4)
                                 .set_required_features(features)
                                 .set_required_features_11(features11)
                                 .set_required_features_12(features12)
                                 .set_required_features_13(features13)
                                 .set_required_features_14(features14)
                                 .select();
    if (!r_physical_device.has_value()) {
        effect::log_err(
            std::format("Failed to select physical device {}",
                        r_physical_device.detailed_failure_reasons()),
            std::source_location::current(), true);
    }
    auto physical_device = r_physical_device.value();
    vkb::DeviceBuilder builder{physical_device};
    auto r_device = builder.build();
    if (!r_device.has_value()) {
        effect::log_err(std::format("Failed to build device {}",
                                    r_device.detailed_failure_reasons()),
                        std::source_location::current(), true);
    }

    auto device = r_device.value();

    VmaAllocatorCreateInfo allocator_info{};
    allocator_info.flags = VMA_ALLOCATOR_CREATE_EXT_MEMORY_BUDGET_BIT |
                           VMA_ALLOCATOR_CREATE_BUFFER_DEVICE_ADDRESS_BIT;
    allocator_info.vulkanApiVersion = VK_API_VERSION_1_4;
    allocator_info.device = device.device;
    allocator_info.instance = instance.instance;
    allocator_info.physicalDevice = physical_device.physical_device;
    VmaAllocator allocator;
    api::vulkan::check_result(static_cast<vk::Result>(vmaCreateAllocator(
                                  &allocator_info, &allocator)),
                              std::source_location::current(), true);
    return Device{device.device, physical_device.physical_device, device,
                  allocator};
}
