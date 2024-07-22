#include "descriptors.h"
#include <print>
#include <type_traits>
#include <vulkan/vulkan_structs.hpp>

namespace effect {
DescriptorLayoutBuilder &
DescriptorLayoutBuilder::add_binding(uint32_t binding,
                                     vk::DescriptorType type) {
    auto bind = vk::DescriptorSetLayoutBinding{}
                    .setBinding(binding)
                    .setDescriptorCount(1)
                    .setDescriptorType(type);
    bindings.push_back(bind);
    return *this;
}
DescriptorLayoutBuilder &
DescriptorLayoutBuilder::set_handles(vk::Device device) {
    this->device = device;
    return *this;
}
DescriptorLayoutBuilder &
DescriptorLayoutBuilder::set_shader_stages(vk::ShaderStageFlags shader_stages) {
    this->shader_stages = shader_stages;
    return *this;
}
DescriptorLayoutBuilder &DescriptorLayoutBuilder::set_p_next(void *p_next) {
    this->p_next = p_next;
    return *this;
}
DescriptorLayoutBuilder &
DescriptorLayoutBuilder::set_flags(vk::DescriptorSetLayoutCreateFlags flags) {
    this->flags = flags;
    return *this;
}

DescriptorLayoutBuilder &DescriptorLayoutBuilder::clear_bindings() {
    bindings.clear();
    return *this;
}

vk::DescriptorSetLayout DescriptorLayoutBuilder::build() {
    if (device == nullptr) {
        std::println(
            "Error (DescriptorLayoutBuilder::build()): Handles uninitialised.");
        std::abort();
    }

    for (auto &binding : bindings) {
        binding.stageFlags = shader_stages;
    }

    auto create_info = vk::DescriptorSetLayoutCreateInfo{}
                           .setPNext(p_next)
                           .setBindings(bindings)
                           .setBindingCount(bindings.size())
                           .setFlags(flags);
    return device.createDescriptorSetLayout(create_info);
}

} // namespace effect
