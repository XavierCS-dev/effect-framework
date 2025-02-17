#ifndef EFFECT_DESCRIPTOR_MANAGEMENT_H
#define EFFECT_DESCRIPTOR_MANAGEMENT_H

#include "descriptor_pool.h"
#include "descriptor_writer.h"
#include "descriptors.h"
#include <string>
#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

// Multithread queued writes later on
class DescriptorManager {
  public:
    DescriptorManager(vk::Device device,
                      std::vector<PoolSizeRatio> pool_ratios);

    std::vector<DescriptorSet>
    allocate_sets(vk::Device device,
                  std::span<effect::DescriptorSetLayout> layouts);
    template <typename WriteDescriptorType>
    void write_descriptors(std::span<WriteDescriptorType> writes);
    template <typename WriteDescriptorType>
    void write_descriptors(WriteDescriptorType& write);
    template <typename WriteDescriptorType>
    void write_descriptors_immediate(vk::Device device,
                                     std::span<WriteDescriptorType> writes);
    template <typename WriteDescriptorType>
    void write_descriptors_immediate(vk::Device device,
                                     WriteDescriptorType& write);

    void flush_writes(vk::Device device);
    void reset_pools(vk::Device device);

  private:
    effect::DescriptorPool create_pool(vk::Device device, uint32_t max_sets);
    std::vector<effect::DescriptorPool> m_pools{};
    std::vector<effect::DescriptorPool> m_full_pools{};
    std::vector<PoolSizeRatio> m_pool_ratios{};
    effect::DescriptorWriter m_writer{};
};

} // namespace effect

#endif
