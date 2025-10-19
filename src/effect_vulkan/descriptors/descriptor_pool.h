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

// Allocate stupid high number of combined image sampler, and re-allocating
// won't be necessaru
class DescriptorPool {
  public:
    DescriptorPool(vk::DescriptorPool pool) : m_pool{pool} {}

    void allocate_descriptor_set(const Device& device, DescriptorSet& out_set);
    void write_descriptor_set(const Device& device,
                              vk::WriteDescriptorSet write);

    // layouts are someone elses responsibility
    void destroy(const Device& device);

  private:
    vk::DescriptorPool m_pool{};
};

} // namespace effect::api::vulkan

#endif
