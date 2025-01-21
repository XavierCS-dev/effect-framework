#ifndef EFFECT_DESCRIPTORS_H
#define EFFECT_DESCRIPTORS_H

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

class DescriptorLayoutBuilder {
  public:
    DescriptorLayoutBuilder&
    set_descriptors(std::vector<ResourceDescriptor>& descriptors);
    DescriptorLayoutBuilder& set_p_next(void* p_next);
    DescriptorLayoutBuilder&
    set_flags(vk::DescriptorSetLayoutCreateFlags flags);
    vk::DescriptorSetLayout build(vk::Device device);

    void* p_next{nullptr};
    vk::DescriptorSetLayoutCreateFlags flags{};
    std::vector<vk::DescriptorSetLayoutBinding> bindings{};
};

struct PoolSizeRatio {
    vk::DescriptorType type{};
    float ratio{};
};

class DescriptorAllocator {
  public:
    void init_pool(vk::Device device, uint32_t initial_sets,
                   std::span<PoolSizeRatio> pool_ratios);
    void clear_pools(vk::Device device);
    void destroy_pools(vk::Device device);
    vk::DescriptorSet allocate(vk::Device device,
                               vk::DescriptorSetLayout layout,
                               void* p_next = nullptr);
    vk::DescriptorPool get_pool(vk::Device device);
    vk::DescriptorPool create_pool(vk::Device device, uint32_t set_count,
                                   std::span<PoolSizeRatio> pool_ratios);
    std::vector<PoolSizeRatio> ratios;
    std::vector<vk::DescriptorPool> full_pools{};
    std::vector<vk::DescriptorPool> ready_pools{};
    uint32_t sets_per_pool;
};

class DescriptorAllocatorBuilder {
  public:
    vk::Device device{};
    std::span<PoolSizeRatio> pool_ratios{};
    uint32_t set_count{};

    DescriptorAllocatorBuilder& set_handles(vk::Device device);
    DescriptorAllocatorBuilder&
    set_pool_ratios(std::span<PoolSizeRatio> pool_ratios);
    DescriptorAllocatorBuilder& set_set_count(uint32_t set_count);

    DescriptorAllocator build();
};

class DescriptorWriter {
  public:
    // vkguide is abusing gurantees to keep pointers to elements here valid.
    // find less hacky way of doing this?
    std::deque<vk::DescriptorImageInfo> image_infos{};
    std::deque<vk::DescriptorBufferInfo> buffer_infos{};
    std::vector<vk::WriteDescriptorSet> writes{};

    void write_image(int binding, vk::ImageView image_view, vk::Sampler sampler,
                     vk::ImageLayout image_layout,
                     vk::DescriptorType descriptor_type);
    void write_buffer(int binding, vk::Buffer buffer, size_t size,
                      size_t offset, vk::DescriptorType descriptor_type);

    void clear();
    void update_set(vk::Device device, vk::DescriptorSet descriptor_set);
};

} // namespace effect

#endif
