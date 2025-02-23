#include "descriptor_pool.h"
#include "descriptor_writer.h"
#include <algorithm>
#include <iterator>

using namespace effect;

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

DescriptorPoolBuilder&
DescriptorPoolBuilder::set_pool_ratios(std::vector<PoolSizeRatio> ratios) {
    this->pool_ratios = ratios;
    return *this;
}

DescriptorPool DescriptorPoolBuilder::build(vk::Device device) {

    std::vector<vk::DescriptorPoolSize> pool_sizes{};
    for (auto ratio : pool_ratios) {
        auto count =
            static_cast<int>(ratio.ratio * static_cast<float>(this->max_sets));
        pool_sizes.emplace_back(vk::DescriptorPoolSize{}
                                    .setType(ratio.type)
                                    .setDescriptorCount(count));
    }

    auto pool_info = vk::DescriptorPoolCreateInfo{}
                         .setPoolSizes(pool_sizes)
                         .setFlags(this->flags)
                         .setMaxSets(this->max_sets)
                         .setPNext(this->pnext);

    auto descriptor_pool = device.createDescriptorPool(pool_info);
    return DescriptorPool{descriptor_pool, this->max_sets};
}

std::expected<std::vector<vk::DescriptorSet>, EffectError>
DescriptorPool::allocate_descriptor_sets(vk::Device device,
                                         std::span<DescriptorSetLayout> layouts,
                                         void* pnext) {
    std::vector<vk::DescriptorSetLayout> vk_layouts{};
    vk_layouts.reserve(layouts.size());
    for (auto& layout : layouts) {
        vk_layouts.push_back(layout.layout);
    }
    auto alloc_info = vk::DescriptorSetAllocateInfo{}
                          .setDescriptorPool(this->m_pool)
                          .setSetLayouts(vk_layouts)
                          .setDescriptorSetCount(layouts.size())
                          .setPNext(pnext);
    try {
        return device.allocateDescriptorSets(alloc_info);
    } catch (...) {
        /*
        Possible exceptions:
        VK_ERROR_OUT_OF_HOST_MEMORY
        VK_ERROR_OUT_OF_DEVICE_MEMORY
        VK_ERROR_FRAGMENTED_POOL
        VK_ERROR_OUT_OF_POOL_MEMORY
        */
        return std::unexpected(EffectError::OutOfMemory);
    }
}

void DescriptorPool::reset_pool(vk::Device device) {
    device.resetDescriptorPool(this->m_pool);
}

uint32_t DescriptorPool::max_sets() { return this->m_max_sets; }
