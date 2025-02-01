#ifndef EFFECT_DESCRIPTOR_MANAGEMENT_H
#define EFFECT_DESCRIPTOR_MANAGEMENT_H

#include "descriptors.h"
#include <string>
#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

class DescriptorManager {
  public:
    // Allocate the sets with their respective IDs, if the ID already exists,
    // crash
    std::vector<DescriptorSet>
    allocate_sets(vk::Device device,
                  std::span<vk::DescriptorSetLayout> layouts);
    // Need to implement this on a pool level first
    void write_sets(vk::Device device, std::span<DescriptorSet> sets,
                    std::span<vk::WriteDescriptorSet> writes);
    void reset_pools(vk::Device device);

  private:
    effect::DescriptorPool create_pool(vk::Device device, uint32_t max_sets);
    std::vector<effect::DescriptorPool> pools;
    std::vector<effect::DescriptorPool> full_pools;
    std::vector<PoolSizeRatio> pool_ratios;
};

} // namespace effect

#endif
