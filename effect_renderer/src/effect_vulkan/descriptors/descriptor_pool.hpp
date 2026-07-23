#ifndef EFFECT_VULKAN_DESCRIPTOR_POOL_HPP
#define EFFECT_VULKAN_DESCRIPTOR_POOL_HPP

#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/device/device.hpp"
#include <effect_common/util/util_macros.hpp>
#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>
namespace effect::renderer::vulkan {

struct DescriptorPoolDesc {
    std::vector<vk::DescriptorPoolSize> sizes{};
    vk::DescriptorPoolCreateFlags flags{};
};

// Allocate stupid high number of combined image sampler, and re-allocating
// won't be necessaru
class DescriptorPool {
  public:
    DescriptorPool(vk::DescriptorPool pool) : m_pool{pool} {}

    static DescriptorPool build(const Device& device,
                                const DescriptorPoolDesc& desc);

    DescriptorPool(const DescriptorPool&) = delete;
    DescriptorPool& operator=(const DescriptorPool&) = delete;
    DescriptorPool(DescriptorPool&& other)
        : m_pool{std::exchange(other.m_pool, nullptr)} {}
    DescriptorPool& operator=(DescriptorPool&&) = delete;
    ~DescriptorPool() = default;

    void allocate_descriptor_set(const Device& device, DescriptorSet& out_set);
    void write_image_descriptor_set(const Device& device, DescriptorSet& set,
                                    vk::ImageLayout layout,
                                    vk::DescriptorType descriptor_type,
                                    vk::ImageView view, vk::Sampler sampler);

    // layouts are someone elses responsibility
    void destroy(const Device& device);

  private:
    vk::DescriptorPool m_pool{};
};

} // namespace effect::renderer::vulkan

#endif
