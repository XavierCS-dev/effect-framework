#include "effect/device/instance_builder.h"
#include "effect/descriptors/descriptors.h"
#include "effect/device/instance.h"
#include "effect/device/instance_concept.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/device/instance.h"
#include "effect_vulkan/device/instance_builder.h"
#include "effect_vulkan/queue/queue.h"
#include "effect_vulkan/swapchain/swapchain.h"
#include <cstdlib>
#include <print>
#include <vulkan/vulkan_structs.hpp>

using namespace effect;

std::variant<Instance<api::vulkan::Instance, api::vulkan::Device,
                      api::vulkan::Swapchain, api::vulkan::Queue>>
InstanceBuilder::build() {
    switch (graphics_api) {
    case GraphicsAPI::VULKAN:
        return Instance<api::vulkan::Instance, api::vulkan::Device,
                        api::vulkan::Swapchain, api::vulkan::Queue>{
            init_vulkan_instance(), graphics_api};
    case GraphicsAPI::WEBGPU:
        std::println("API NOT SUPPORTED");
        std::abort();
    };
    std::abort();
}

api::vulkan::Instance InstanceBuilder::init_vulkan_instance() {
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
