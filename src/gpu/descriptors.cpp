#include "descriptors.h"
#include "effect_debug.h"
#include "util.h"
#include <expected>
#include <print>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect;

DescriptorSetLayoutBuilder& DescriptorSetLayoutBuilder::set_descriptors(
    std::vector<ResourceDescriptor>& descriptors) {
    for (auto descriptor : descriptors) {
        auto bind = vk::DescriptorSetLayoutBinding{}
                        .setBinding(descriptor.binding)
                        .setDescriptorCount(descriptor.descriptor_count)
                        .setDescriptorType(descriptor.type)
                        .setStageFlags(descriptor.shader_stage);
        bindings.emplace_back(bind);
    }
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

vk::DescriptorSetLayout DescriptorSetLayoutBuilder::build(vk::Device device) {
// Need to Add CMAKE flag for a debug mode which sets a macro variable, so
// this can be compiled out
#ifndef NDEBUG
    if (device == nullptr) {
        std::println(
            "Error (DescriptorLayoutBuilder::build()): Device uninitialised.");
        std::abort();
    }
#endif
    auto create_info = vk::DescriptorSetLayoutCreateInfo{}
                           .setPNext(this->pnext)
                           .setBindings(this->bindings)
                           .setFlags(this->flags);
    return device.createDescriptorSetLayout(create_info);
}

DescriptorPoolBuilder& DescriptorPoolBuilder::set_pnext(void* pnext) {
    this->pnext = pnext;
    return *this;
}

DescriptorPoolBuilder&
DescriptorPoolBuilder::set_flags(vk::DescriptorPoolCreateFlags flags) {
    this->flags = flags;
    return *this;
}

DescriptorPoolBuilder& DescriptorPoolBuilder::set_max_sets(uint32_t max_sets) {
    this->max_sets = max_sets;
    return *this;
}

DescriptorPoolBuilder& DescriptorPoolBuilder::set_pool_sizes(
    std::vector<vk::DescriptorPoolSize> pool_sizes) {
    this->pool_sizes = pool_sizes;
    return *this;
}

DescriptorPool DescriptorPoolBuilder::build(vk::Device device) {

    auto pool_info = vk::DescriptorPoolCreateInfo{}
                         .setPoolSizes(this->pool_sizes)
                         .setFlags(this->flags)
                         .setMaxSets(this->max_sets)
                         .setPNext(this->pnext);

    auto descriptor_pool = device.createDescriptorPool(pool_info);
    return DescriptorPool{descriptor_pool, this->max_sets};
}

std::expected<std::vector<vk::DescriptorSet>, EffectError>
DescriptorPool::allocate_descriptor_sets(
    vk::Device device, std::vector<vk::DescriptorSetLayout>& layouts,
    void* pnext) {
    if (this->current_sets + layouts.size() > this->max_sets) {
        return std::unexpected(EffectError::OutOfMemory);
    }
    this->current_sets += layouts.size();
    auto alloc_info = vk::DescriptorSetAllocateInfo{}
                          .setDescriptorPool(this->pool)
                          .setSetLayouts(layouts)
                          .setDescriptorSetCount(layouts.size())
                          .setPNext(pnext);
    return device.allocateDescriptorSets(alloc_info);
}

void DescriptorPool::free_descriptor_sets(
    vk::Device device, std::vector<vk::DescriptorSet>& descriptor_sets) {
    device.freeDescriptorSets(this->pool, descriptor_sets);
}

void DescriptorPool::reset_pool(vk::Device device) {
    device.resetDescriptorPool(this->pool);
}

uint32_t DescriptorPool::get_max_sets() { return this->max_sets; }
