#ifndef EFFECT_DESCRIPTORS_H
#define EFFECT_DESCRIPTORS_H

#include "effect_debug.h"
#include <deque>
#include <span>
#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>
namespace effect {

class ResourceDescriptor {
  public:
    uint32_t binding;
    uint32_t descriptor_count;
    vk::DescriptorType type;
    vk::ShaderStageFlags shader_stage;

    ResourceDescriptor& set_binding(uint32_t binding);
    ResourceDescriptor& set_descriptor_count(uint32_t descriptor_count);
    ResourceDescriptor& set_type(vk::DescriptorType type);
    ResourceDescriptor& set_shader_stages(vk::ShaderStageFlags shader_stages);
};

class DescriptorSetLayoutBuilder {
  public:
    DescriptorSetLayoutBuilder&
    set_descriptors(std::vector<ResourceDescriptor>& descriptors);
    DescriptorSetLayoutBuilder& set_pnext(void* pnext);
    DescriptorSetLayoutBuilder&
    set_flags(vk::DescriptorSetLayoutCreateFlags flags);
    vk::DescriptorSetLayout build(vk::Device device);

    void* pnext{nullptr};
    vk::DescriptorSetLayoutCreateFlags flags{};
    std::vector<vk::DescriptorSetLayoutBinding> bindings{};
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
                             std::vector<vk::DescriptorSetLayout>& layouts,
                             void* pnext = nullptr);
    vk::Result write_descriptor_sets();
    void free_descriptor_sets(vk::Device device,
                              std::vector<vk::DescriptorSet>& descriptor_sets);
    void reset_pool(vk::Device device);

    uint32_t get_max_sets();

  private:
    uint32_t max_sets;
    uint32_t current_sets{0};
    vk::DescriptorPool pool;
};

class DescriptorPoolBuilder {
  public:
    DescriptorPoolBuilder& set_pnext(void* pnext);
    DescriptorPoolBuilder& set_flags(vk::DescriptorPoolCreateFlags flags);
    DescriptorPoolBuilder& set_max_sets(uint32_t max_sets);
    DescriptorPoolBuilder&
    set_pool_sizes(std::vector<vk::DescriptorPoolSize> pool_sizes);

    DescriptorPool build(vk::Device device);

    void* pnext{nullptr};
    vk::DescriptorPoolCreateFlags flags{};
    uint32_t max_sets{};
    std::vector<vk::DescriptorPoolSize> pool_sizes{};
};

} // namespace effect

#endif
