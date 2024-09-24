#include "descriptors.h"
#include "util.h"
#include <print>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect;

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
    util::check_error(device.allocateDescriptorSets(&info, &descriptor_set),
                      "DescriptorAllocator::allocate()");
    return descriptor_set;
}

vk::DescriptorPool DescriptorAllocatorGrowable::get_pool(vk::Device device) {
    vk::DescriptorPool new_pool{};
    if (ready_pools.size() != 0) {
        new_pool = ready_pools.back();
        ready_pools.pop_back();
    } else {
        new_pool = create_pool(device, sets_per_pool, ratios);
        sets_per_pool = sets_per_pool * 1.5; // increase size by 50%
        // limits the max amount of sets per pool
        if (sets_per_pool > 4092) {
            sets_per_pool = 4092;
        }
    }
    return new_pool;
}

vk::DescriptorPool
DescriptorAllocatorGrowable::create_pool(vk::Device device, uint32_t set_count,
                                         std::span<PoolSizeRatio> pool_ratios) {
    std::vector<vk::DescriptorPoolSize> pool_sizes{};
    for (auto ratio : pool_ratios) {
        pool_sizes.push_back(
            vk::DescriptorPoolSize{}
                .setType(ratio.type)
                .setDescriptorCount(uint32_t(ratio.ratio * set_count)));
    }

    auto pool_info = vk::DescriptorPoolCreateInfo{}
                         .setFlags(vk::DescriptorPoolCreateFlags{})
                         .setMaxSets(set_count)
                         .setPoolSizeCount(pool_sizes.size())
                         .setPoolSizes(pool_sizes);
    return device.createDescriptorPool(pool_info, nullptr);
}

void DescriptorAllocatorGrowable::init_pool(
    vk::Device device, uint32_t max_sets,
    std::span<PoolSizeRatio> pool_ratios) {
    ratios.clear();
    for (auto ratio : pool_ratios) {
        ratios.push_back(ratio);
    }

    auto new_pool = create_pool(device, max_sets, ratios);

    sets_per_pool = max_sets * 1.5;
    ready_pools.push_back(new_pool);
}

void DescriptorAllocatorGrowable::clear_pools(vk::Device device) {
    for (auto pool : ready_pools) {
        device.resetDescriptorPool(pool);
    }
    for (auto pool : full_pools) {
        device.resetDescriptorPool(pool);
        ready_pools.push_back(pool);
    }
    full_pools.clear();
}

void DescriptorAllocatorGrowable::destroy_pools(vk::Device device) {
    for (auto pool : ready_pools) {
        device.destroyDescriptorPool(pool);
    }
    ready_pools.clear();
    for (auto pool : full_pools) {
        device.destroyDescriptorPool(pool);
    }
    full_pools.clear();
}

vk::DescriptorSet DescriptorAllocatorGrowable::allocate(
    vk::Device device, vk::DescriptorSetLayout layout, void *p_next) {
    auto pool_to_use = get_pool(device);
    auto alloc_info = vk::DescriptorSetAllocateInfo{}
                          .setPNext(p_next)
                          .setDescriptorPool(pool_to_use)
                          .setDescriptorSetCount(1)
                          .setSetLayouts(layout);
    auto descriptor_set = device.allocateDescriptorSets(alloc_info);
    ready_pools.push_back(pool_to_use);
    return descriptor_set.back();
}

void DescriptorWriter::write_buffer(int binding, vk::Buffer buffer, size_t size,
                                    size_t offset,
                                    vk::DescriptorType descriptor_type) {
    vk::DescriptorBufferInfo &info = buffer_infos.emplace_back(
        vk::DescriptorBufferInfo{}.setBuffer(buffer).setOffset(offset).setRange(
            size));
    auto write = vk::WriteDescriptorSet{}
                     .setDstBinding(binding)
                     .setDstSet(nullptr)
                     .setDescriptorCount(1)
                     .setDescriptorType(descriptor_type)
                     .setBufferInfo(info);
    writes.push_back(write);
}

void DescriptorWriter::write_image(int binding, vk::ImageView image_view,
                                   vk::Sampler sampler, vk::ImageLayout layout,
                                   vk::DescriptorType descriptor_type) {
    vk::DescriptorImageInfo &info =
        image_infos.emplace_back(vk::DescriptorImageInfo{}
                                     .setSampler(sampler)
                                     .setImageView(image_view)
                                     .setImageLayout(layout));
    auto write = vk::WriteDescriptorSet{}
                     .setDstBinding(binding)
                     .setDstSet(nullptr)
                     .setDescriptorCount(1)
                     .setImageInfo(info);
    writes.push_back(write);
}

void DescriptorWriter::clear() {
    image_infos.clear();
    writes.clear();
    buffer_infos.clear();
}

void DescriptorWriter::update_set(vk::Device device,
                                  vk::DescriptorSet descriptor_set) {
    for (vk::WriteDescriptorSet &write : writes) {
        write.dstSet = descriptor_set;
    }

    device.updateDescriptorSets(writes.size(), writes.data(), 0, nullptr);
}
