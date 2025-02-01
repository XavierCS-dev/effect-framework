
#include "descriptor_set.h"
#include <vulkan/vulkan_structs.hpp>
using namespace effect;

DescriptorSetLayoutBuilder& DescriptorSetLayoutBuilder::set_descriptors(
    std::vector<ResourceDescriptor> descriptors) {
    this->descriptors = descriptors;
    return *this;
}

DescriptorSetLayoutBuilder& DescriptorSetLayoutBuilder::set_pnext(void* pnext) {
    this->pnext = pnext;
    return *this;
}

// https://docs.vulkan.org/samples/latest/samples/extensions/descriptor_indexing/README.html
DescriptorSetLayoutBuilder& DescriptorSetLayoutBuilder::set_flags(
    vk::DescriptorSetLayoutCreateFlags flags) {
    this->flags = flags;
    return *this;
}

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
                           .setPNext(this->pnext)
                           .setBindings(layout_bindings)
                           .setFlags(this->flags);
    auto layout = device.createDescriptorSetLayout(create_info);
    return {layout, std::move(this->descriptors), flags};
}

effect::DescriptorPool* DescriptorSet::get_pool() { return this->pool; }

vk::DescriptorSet DescriptorSet::get_set() { return this->set; }

const DescriptorSetLayout& DescriptorSet::get_layout() {
    return const_cast<DescriptorSetLayout&>(this->layout);
}
