#include "effect/instance/instance_builder.h"
#include "effect_vulkan/device/instance.h"
#include "effect_vulkan/device/instance_builder.h"
#include <cstdlib>
#include <vulkan/vulkan_structs.hpp>

using namespace effect;

template <>
api::vulkan::Instance InstanceBuilder<api::vulkan::Instance>::build() {
    std::array<uint32_t, 3> api_version = {1, 3, 0};
    auto features12 =
        vk::PhysicalDeviceVulkan12Features{}
            .setTimelineSemaphore(true)
            .setBufferDeviceAddress(true)
            .setDescriptorIndexing(true)
            .setShaderSampledImageArrayNonUniformIndexing(true)
            .setDescriptorBindingSampledImageUpdateAfterBind(true)
            .setShaderUniformBufferArrayNonUniformIndexing(true)
            .setDescriptorBindingUniformBufferUpdateAfterBind(true)
            .setShaderStorageBufferArrayNonUniformIndexing(true)
            .setDescriptorBindingStorageBufferUpdateAfterBind(true)
            .setDescriptorBindingPartiallyBound(true);
    auto features13 = vk::PhysicalDeviceVulkan13Features{}
                          .setSynchronization2(true)
                          .setDynamicRendering(true);

    return api::vulkan::InstanceBuilder{}
        .set_app_name(app_name)
        .set_debug_enable(debug_enable)
        .set_vulkan_12_features(features12)
        .set_vulkan_13_features(features13)
        .set_api_version(api_version)
        .build();
}
