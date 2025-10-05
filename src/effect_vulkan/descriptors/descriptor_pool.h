#ifndef EFFECT_VULKAN_DESCRIPTOR_POOL_H
#define EFFECT_VULKAN_DESCRIPTOR_POOL_H

#include "effect/util/util_macros.h"
#include "effect_vulkan/descriptors/descriptor_set.h"
#include "effect_vulkan/device/device.h"
#include <unordered_map>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>
namespace effect::api::vulkan {

class DescriptorPool {
  public:
    DescriptorPool(vk::Device device, vk::DescriptorPool pool)
        : m_device{device}, m_pool{pool} {}

    DescriptorSet
    allocate_descriptor_set(const Device& device,
                            vk::DescriptorSetLayoutCreateInfo create_info);
    void write_descriptor_set(DescriptorSet& set, vk::WriteDescriptorSet write);

    // Sets will be destroyed together with the pool. I can't think of a reason
    // to need to destroy separately
    void destroy(const Device& device);

  private:
    vk::Device m_device;
    vk::DescriptorPool m_pool{};
    // purely to track the sets and destroy their layouts which aren't destroyed
    // by the pool automatically
    std::unordered_map<uint64_t, DescriptorSet> m_sets{};
    // One pool size per type!
    std::unordered_map<vk::DescriptorType, vk::DescriptorPoolSize>
        m_pool_sizes{};
    // If can't allocate any more, should just crash, as the amount of
    // descriptors and descriptor sets needed will be carefully managed by
    // myself
    // Recreation can come later if needed
    std::unordered_map<vk::DescriptorType, uint32_t> m_usage{};
    uint32_t m_max_sets{};
};

} // namespace effect::api::vulkan

#endif
