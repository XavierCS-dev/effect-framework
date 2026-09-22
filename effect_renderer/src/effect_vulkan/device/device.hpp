#ifndef EFFECT_VULKAN_DEVICE_H
#define EFFECT_VULKAN_DEVICE_H

#include "effect_common/util/util_macros.hpp"
#include "effect_renderer/common.hpp"
#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/image/image.hpp"
#include "effect_vulkan/pipeline/compute_pipeline.hpp"
#include "effect_vulkan/pipeline/graphics_pipeline.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include "effect_vulkan/texture/sampler.hpp"
#include "vma.h"
#include "vulkan/vulkan.hpp"
#include <VkBootstrap.h>
#include <array>
#include <memory>
#include <span>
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
           vk::DescriptorPool pool, DeviceProperties properties)
        : m_device{device}, m_physical_device{physical_device},
          m_vkb_device{vkb_device}, m_allocator{allocator}, m_pool{pool},
          m_properties{properties} {}

    static std::unique_ptr<Device> build(const DeviceDesc& desc);

    Device(const Device&) = delete;
    Device& operator=(const Device&) = delete;
    Device(Device&& other) = delete;
    Device& operator=(Device&&) = delete;
    ~Device() = default;

    Pipeline create_graphics_pipeline(
        const GraphicsPipelineDesc& desc,
        std::span<const BindingSet, ImageCapabilities::MaxCapabilities>
            descriptors) const;
    Pipeline create_compute_pipeline(
        const ComputePipelineDesc& desc,
        std::span<const BindingSet, ImageCapabilities::MaxCapabilities>
            descriptors) const;
    Image create_image(const ImageDesc& desc) const;
    UnmanagedBuffer create_buffer(const BufferDesc& desc) const;
    Sampler create_sampler(const SamplerDesc& desc) const;
    DescriptorSet
    create_descriptor_set(const DescriptorSetLayout& layout) const;
    DescriptorSetLayout
    create_descriptor_set_layout(const DescriptorSetLayoutDesc& desc) const;

    void update_descriptor_sets(const DescriptorSet& set,
                                const DescriptorWriteDesc& desc) const;

    void destroy_pipeline(Pipeline& pipeline) const;
    void destroy_image(Image& image) const;
    void destroy_buffer(UnmanagedBuffer& buffer) const;
    void destroy_sampler(Sampler& sampler) const;
    void destroy_descriptor_set(DescriptorSet& set) const;
    void destroy_descriptor_set_layout(DescriptorSetLayout& layout) const;

    vk::DeviceAddress get_buffer_address(const UnmanagedBuffer& buffer) const;

    void wait_idle() const { m_device.waitIdle(); }

    void destroy();

  private:
    vk::Device m_device;
    vk::PhysicalDevice m_physical_device;
    vkb::Device m_vkb_device;
    VmaAllocator m_allocator;
    vk::DescriptorPool m_pool;
    DeviceProperties m_properties;
};

} // namespace effect::renderer::vulkan

#endif
