#ifndef EFFECT_DESCRIPTORS_H
#define EFFECT_DESCRIPTORS_H

#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>
namespace effect {

class DescriptorLayoutBuilder {
  public:
    DescriptorLayoutBuilder &add_binding(uint32_t binding,
                                         vk::DescriptorType type);
    DescriptorLayoutBuilder &set_handles(vk::Device device);
    DescriptorLayoutBuilder &
    set_shader_stages(vk::ShaderStageFlags shader_stages);
    DescriptorLayoutBuilder &set_p_next(void *p_next);
    DescriptorLayoutBuilder &
    set_flags(vk::DescriptorSetLayoutCreateFlags flags);

    DescriptorLayoutBuilder &clear_bindings();
    vk::DescriptorSetLayout build();

    vk::Device device{nullptr};
    vk::ShaderStageFlags shader_stages{};
    void *p_next{nullptr};
    vk::DescriptorSetLayoutCreateFlags flags{};
    std::vector<vk::DescriptorSetLayoutBinding> bindings{};
};

class DescriptorAllocator {
  public:
    struct PoolSizeRatio {
        vk::DescriptorType type{};
        float ratio{};
    };

    vk::DescriptorPool pool{};

    void init_pool(vk::Device device, uint32_t max_sets,
                   std::span<PoolSizeRatio> pool_ratios);
    void clear_descriptors(vk::Device device);
    void destroy_pool(vk::Device device);

    vk::DescriptorSet allocate(vk::Device device,
                               vk::DescriptorSetLayout layout);
};

} // namespace effect

#endif
