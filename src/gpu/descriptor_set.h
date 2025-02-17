#ifndef EFFECT_DESCRIPTOR_SET
#define EFFECT_DESCRIPTOR_SET

#include <cstdint>
#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>

namespace effect {

class DescriptorPool;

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

struct DescriptorSetLayout {
    vk::DescriptorSetLayout layout;
    std::vector<ResourceDescriptor> bindings;
    vk::DescriptorSetLayoutCreateFlags flags;
};

class DescriptorSetLayoutBuilder {
  public:
    DescriptorSetLayoutBuilder&
    set_descriptors(std::vector<ResourceDescriptor> bindings);
    DescriptorSetLayoutBuilder& set_pnext(void* pnext);
    DescriptorSetLayoutBuilder&
    set_flags(vk::DescriptorSetLayoutCreateFlags flags);
    DescriptorSetLayout build(vk::Device device);

    void* pnext{nullptr};
    vk::DescriptorSetLayoutCreateFlags flags{};
    std::vector<ResourceDescriptor> descriptors{};
};

// having a pointer to the pool like this may cause issues...watch out when
// multithreading
class DescriptorSet {
  public:
    DescriptorSet() = delete;

    DescriptorSet(vk::DescriptorSet set, DescriptorSetLayout layout,
                  effect::DescriptorPool* pool)
        : m_set{set}, m_pool{pool}, m_layout{layout} {}

    effect::DescriptorPool* pool();
    vk::DescriptorSet set();
    const DescriptorSetLayout& layout();

  private:
    effect::DescriptorPool* m_pool{nullptr};
    vk::DescriptorSet m_set{nullptr};
    DescriptorSetLayout m_layout;
};

}; // namespace effect
#endif
