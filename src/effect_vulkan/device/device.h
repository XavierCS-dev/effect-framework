#ifndef EFFECT_VULKAN_DEVICE_H
#define EFFECT_VULKAN_DEVICE_H

#include "effect/util/util_macros.h"
#include "vma.h"
#include <VkBootstrap.h>
#include <utility>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {

struct DeviceFeatureSupport {
    bool resizable_bar;
    bool transfer_queue;
};

class Device {
  public:
    GETTER(device)
    GETTER_REF(vkb_device)
    GETTER(allocator)
    GETTER(physical_device)
    GETTER_REF(feature_support)

    Device(vk::Device device, vk::PhysicalDevice physical_device,
           vkb::Device vkb_device, VmaAllocator allocator,
           DeviceFeatureSupport feature_support)
        : m_device{device}, m_physical_device{physical_device},
          m_vkb_device{vkb_device}, m_allocator{allocator},
          m_feature_support{feature_support} {}

    Device(const Device&) = delete;
    Device& operator=(const Device&) = delete;
    Device(Device&& other) noexcept
        : m_device{std::exchange(other.m_device, nullptr)},
          m_physical_device{std::exchange(other.m_physical_device, nullptr)},
          m_vkb_device{std::exchange(other.m_vkb_device, {})},
          m_allocator{std::exchange(other.m_allocator, nullptr)},
          m_feature_support{other.m_feature_support} {}
    Device& operator=(Device&&) = delete;
    ~Device() = default;

    void destroy();

  private:
    vk::Device m_device;
    vk::PhysicalDevice m_physical_device;
    vkb::Device m_vkb_device;
    VmaAllocator m_allocator;
    const DeviceFeatureSupport m_feature_support;
};

} // namespace effect::api::vulkan

#endif
