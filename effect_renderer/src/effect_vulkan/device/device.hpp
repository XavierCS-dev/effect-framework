#ifndef EFFECT_VULKAN_DEVICE_H
#define EFFECT_VULKAN_DEVICE_H

#include "effect_common/util/util_macros.hpp"
#include "vma.h"
#include <VkBootstrap.h>
#include <utility>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::renderer::vulkan {

struct DeviceProperties {
    float max_sampler_anisotropy{1.0};
};

struct DeviceDesc {
    vk::SurfaceKHR surface{};
    const vkb::Instance& instance{};
};

class Device {
  public:
    GETTER(device)
    GETTER_REF(vkb_device)
    GETTER(allocator)
    GETTER(physical_device)
    GETTER(properties)

    Device(vk::Device device, vk::PhysicalDevice physical_device,
           vkb::Device vkb_device, VmaAllocator allocator,
           DeviceProperties properties)
        : m_device{device}, m_physical_device{physical_device},
          m_vkb_device{vkb_device}, m_allocator{allocator},
          m_properties{properties} {}

    static Device build(const DeviceDesc& desc);

    Device(const Device&) = delete;
    Device& operator=(const Device&) = delete;
    Device(Device&& other) noexcept
        : m_device{std::exchange(other.m_device, nullptr)},
          m_physical_device{std::exchange(other.m_physical_device, nullptr)},
          m_vkb_device{std::exchange(other.m_vkb_device, {})},
          m_allocator{std::exchange(other.m_allocator, nullptr)},
          m_properties{std::exchange(other.m_properties, {})} {}
    Device& operator=(Device&&) = delete;
    ~Device() = default;

    void destroy();

  private:
    vk::Device m_device;
    vk::PhysicalDevice m_physical_device;
    vkb::Device m_vkb_device;
    VmaAllocator m_allocator;
    DeviceProperties m_properties;
};

} // namespace effect::renderer::vulkan

#endif
