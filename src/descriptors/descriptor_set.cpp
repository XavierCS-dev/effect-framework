
#include "descriptor_set.h"
#include <vulkan/vulkan_structs.hpp>
using namespace effect;

DescriptorSetLayout DescriptorSetLayoutBuilder::build(vk::Device device) {
    std::vector<vk::DescriptorSetLayoutBinding> layout_bindings{};
    for (auto descriptor : this->descriptors) {
        layout_bindings.emplace_back(
            vk::DescriptorSetLayoutBinding{}
                .setBinding(descriptor.binding)
                .setDescriptorCount(descriptor.descriptor_count)
                .setDescriptorType(descriptor.type)
                .setStageFlags(descriptor.shader_stage));
    }
    auto create_info = vk::DescriptorSetLayoutCreateInfo{}
                           .setPNext(this->next)
                           .setBindings(layout_bindings)
                           .setFlags(this->flags);
    auto layout = device.createDescriptorSetLayout(create_info);
    return {layout, std::move(this->descriptors), flags};
}

effect::DescriptorPool* DescriptorSet::pool() { return this->m_pool; }

vk::DescriptorSet DescriptorSet::set() { return this->m_set; }

const DescriptorSetLayout& DescriptorSet::layout() {
    return const_cast<DescriptorSetLayout&>(this->m_layout);
}
