#ifndef EFFECT_VULKAN_DEVICE_H
#define EFFECT_VULKAN_DEVICE_H

#include "effect_common/util/util_macros.hpp"
#include "vma.h"
#include <VkBootstrap.h>
#include <memory>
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

    static std::unique_ptr<Device> build(const DeviceDesc& desc);

    Device(const Device&) = delete;
    Device& operator=(const Device&) = delete;
    Device(Device&& other) = delete;
    Device& operator=(Device&&) = delete;
    ~Device() = default;

    Pipeline create_pipeline(const PipelineDesc& desc);
    Image create_image(const ImageDesc& desc);
    UnmanagedBuffer create_buffer(const BufferDesc& desc);
    Sampler create_sampler(const SamplerDesc& desc);
    DescriptorSet create_descriptor_set(const DescriptorSetDesc& desc);

    void destroy_pipeline(Pipeline& pipeline);
    void destroy_image(Image& image);
    void destroy_buffer(UnmanagedBuffer& buffer);
    void destroy_sampler(Sampler& sampler);
    void destroy_descriptor_set(DescriptorSet& set);

    vk::DeviceAddress get_buffer_address(const Buffer& buffer);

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
