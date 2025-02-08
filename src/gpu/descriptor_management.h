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
    // Need to implement this on a pool level first
    void write_buffers(std::span<effect::WriteBufferDescriptor> writes);
    void write_buffers(effect::WriteBufferDescriptor write);
    void
    write_buffers_immediate(vk::Device device,
                            std::span<effect::WriteBufferDescriptor> writes);
    void write_buffers_immediate(vk::Device device,
                                 effect::WriteBufferDescriptor write);

    void flush_writes(vk::Device device);
    void reset_pools(vk::Device device);

  private:
    effect::DescriptorPool create_pool(vk::Device device, uint32_t max_sets);
    std::vector<effect::DescriptorPool> pools{};
    std::vector<effect::DescriptorPool> full_pools{};
    std::vector<PoolSizeRatio> pool_ratios{};
    effect::DescriptorWriter writer{};
};

} // namespace effect

#endif
