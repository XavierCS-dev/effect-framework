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

void DescriptorAllocator::init_pool(vk::Device device, uint32_t max_sets,
                                    std::span<PoolSizeRatio> pool_ratios) {
    auto pool_sizes = std::vector<vk::DescriptorPoolSize>{};
    for (auto ratio : pool_ratios) {
        pool_sizes.push_back(vk::DescriptorPoolSize{}
                                 .setType(ratio.type)
                                 .setDescriptorCount(ratio.ratio * max_sets));
    }

    auto pool_info = vk::DescriptorPoolCreateInfo{}
                         .setFlags(vk::DescriptorPoolCreateFlagBits{})
                         .setMaxSets(max_sets)
                         .setPoolSizeCount(pool_sizes.size())
                         .setPoolSizes(pool_sizes);
    pool = device.createDescriptorPool(pool_info, nullptr);
}

void DescriptorAllocator::clear_descriptors(vk::Device device) {
    device.resetDescriptorPool(pool);
}

void DescriptorAllocator::destroy_pool(vk::Device device) {
    device.destroyDescriptorPool(pool, nullptr);
}

vk::DescriptorSet
DescriptorAllocator::allocate(vk::Device device,
                              vk::DescriptorSetLayout layout) {
    auto info = vk::DescriptorSetAllocateInfo{}
                    .setDescriptorPool(pool)
                    .setDescriptorSetCount(1)
                    .setSetLayouts(layout);
    vk::DescriptorSet descriptor_set{};
    device.allocateDescriptorSets(&info, &descriptor_set);
    return descriptor_set;
}

} // namespace effect
