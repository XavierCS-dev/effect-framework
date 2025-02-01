#ifndef EFFECT_DESCRIPTORS_H
#define EFFECT_DESCRIPTORS_H

#include "descriptor_set.h"
#include "effect_debug.h"
#include <deque>
#include <span>
#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

struct PoolSizeRatio {
    vk::DescriptorType type;
    float ratio;
};

// Descriptor sets will be externally managed
// Multiple pools will be managed, a new one should be created when this one
// fails to allocate. FYI: DescriptorSetLayouts must be known ahead of time...
// DescriptorSets do not, as long as they use the layouts
// DO NOT CLEAR POOLS EVERY FRAME, IT DECIMATES PERFORMANCE, only update
// specific descriptors, this may require descriptor indexing, ie boundless
// descriptors
class DescriptorPool {
  public:
    DescriptorPool(vk::DescriptorPool pool, uint32_t max_sets)
        : pool{pool}, max_sets{max_sets} {}

    std::expected<std::vector<vk::DescriptorSet>, EffectError>
    allocate_descriptor_sets(vk::Device device,
                             std::span<vk::DescriptorSetLayout> layouts,
                             void* pnext = nullptr);
    void
    write_buffer_descriptors(vk::Device device, std::span<DescriptorSet> sets,
                             std::span<vk::DescriptorBufferInfo> buffer_infos);
    // doesn't actually free the set, adds it to a queue.
    void reset_pool(vk::Device device);

    uint32_t get_max_sets();

  private:
    uint32_t max_sets;
    vk::DescriptorPool pool;
};

class DescriptorPoolBuilder {
  public:
    DescriptorPoolBuilder& set_pnext(void* pnext);
    DescriptorPoolBuilder& set_flags(vk::DescriptorPoolCreateFlags flags);
    DescriptorPoolBuilder& set_max_sets(uint32_t max_sets);
    DescriptorPoolBuilder&
    set_pool_ratios(std::vector<PoolSizeRatio> pool_ratios);

    DescriptorPool build(vk::Device device);

    void* pnext{nullptr};
    vk::DescriptorPoolCreateFlags flags{};
    uint32_t max_sets{};
    std::vector<PoolSizeRatio> pool_ratios{};
};

} // namespace effect

#endif
