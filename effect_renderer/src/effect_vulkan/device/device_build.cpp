#include "effect_common/debug/logger.hpp"
#include "effect_renderer/limits.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/util/util.hpp"
#include "vulkan/vulkan.hpp"
#include <memory>
#include <vector>
#include <vulkan/vulkan_core.h>

using namespace effect::renderer::vulkan;

bool check_blit_support(vk::PhysicalDevice physical_device) {
    // TODO: create fallback options in the future
    auto properties =
        physical_device.getFormatProperties(vk::Format::eR8G8B8A8Srgb);
    bool blit_src = (properties.optimalTilingFeatures &
                     vk::FormatFeatureFlagBits::eBlitSrc) ==
                    vk::FormatFeatureFlagBits::eBlitSrc;
    bool blit_dst = (properties.optimalTilingFeatures &
                     vk::FormatFeatureFlagBits::eBlitDst) ==
                    vk::FormatFeatureFlagBits::eBlitDst;
    if (!(blit_src && blit_dst)) {
        return false;
    }
    return true;
}

std::unique_ptr<Device> Device::build(const DeviceDesc& desc) {
    vkb::PhysicalDeviceSelector selector{desc.instance};
    auto features = vk::PhysicalDeviceFeatures{}
                        .setLogicOp(true)
                        .setSamplerAnisotropy(true)
                        .setShaderInt16(true);
    auto features11 = vk::PhysicalDeviceVulkan11Features{}
                          .setShaderDrawParameters(true)
                          .setStorageInputOutput16(true)
                          .setStoragePushConstant16(true);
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
    auto r_physical_devices = selector.set_surface(desc.surface)
                                  .set_minimum_version(1, 4)
                                  .set_required_features(features)
                                  .set_required_features_11(features11)
                                  .set_required_features_12(features12)
                                  .set_required_features_13(features13)
                                  .set_required_features_14(features14)
                                  .select_devices();
    if (!r_physical_devices.has_value()) {
        effect::log_err(
            std::format(
                "Failed to select physical device supporting vulkan 1.4 {}",
                r_physical_devices.detailed_failure_reasons()),
            std::source_location::current(), true);
    }
    auto physical_devices = r_physical_devices.value();

    auto physical_device = physical_devices[0];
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
    allocator_info.instance = desc.instance.instance;
    allocator_info.physicalDevice = physical_device.physical_device;
    VmaAllocator allocator;
    check_result(static_cast<vk::Result>(
                     vmaCreateAllocator(&allocator_info, &allocator)),
                 std::source_location::current(), true);
    if (!check_blit_support(physical_device.physical_device)) {
        effect::log_err("Device doesn't support sRGB image blits needed for "
                        "runtime mipmapping",
                        std::source_location::current(), true);
    }

    std::array<vk::DescriptorPoolSize, 4> pool_sizes = {
        vk::DescriptorPoolSize{vk::DescriptorType::eSampler,
                               limits::MAX_SAMPLERS},
        vk::DescriptorPoolSize{vk::DescriptorType::eSampledImage,
                               limits::MAX_TEXTURES},
        vk::DescriptorPoolSize{vk::DescriptorType::eInputAttachment,
                               limits::MAX_COLOUR_ATTACHMENTS +
                                   limits::MAX_DEPTH_ATTACHMENTS},
        vk::DescriptorPoolSize{vk::DescriptorType::eStorageImage,
                               limits::MAX_STORAGE_IMAGES}};

    uint32_t max_sets{0};
    for (auto& pool_size : pool_sizes) {
        max_sets += pool_size.descriptorCount;
    }
    auto pool_info =
        vk::DescriptorPoolCreateInfo{}
            .setPoolSizes(pool_sizes)
            .setMaxSets(max_sets)
            .setFlags(vk::DescriptorPoolCreateFlagBits::eUpdateAfterBind |
                      vk::DescriptorPoolCreateFlagBits::eFreeDescriptorSet);
    auto pool =
        static_cast<vk::Device>(device.device).createDescriptorPool(pool_info);

    DeviceProperties properties{};
    properties.max_sampler_anisotropy =
        device.physical_device.properties.limits.maxSamplerAnisotropy;

    return std::make_unique<Device>(device.device,
                                    physical_device.physical_device, device,
                                    allocator, pool, properties);
}
