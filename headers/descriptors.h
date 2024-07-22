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

} // namespace effect

#endif
