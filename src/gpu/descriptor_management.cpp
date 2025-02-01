#include "descriptor_management.h"
#include "descriptors.h"
#include "effect_debug.h"
#include <ranges>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>

using namespace effect;

DescriptorPool DescriptorManager::create_pool(vk::Device device,
                                              uint32_t max_sets) {
    return DescriptorPoolBuilder{}
        .set_pool_ratios(this->pool_ratios)
        .set_max_sets(max_sets)
        .set_flags(vk::DescriptorPoolCreateFlagBits::eUpdateAfterBind)
        .build(device);
}

std::vector<DescriptorSet>
DescriptorManager::allocate_sets(vk::Device device,
                                 std::span<vk::DescriptorSetLayout> layouts) {
    std::vector<vk::DescriptorSet> vk_sets{};
    effect::DescriptorPool* pool_origin;

    // ISSUE: UNDEFINED BEHVAIOUR, if pools is empty, make sure to initialise it
    // with at least 1 pool!!!!!!
    auto pool = std::move(this->pools.back());
    this->pools.pop_back();
    auto max_sets = pool.get_max_sets() * 2;
    auto expected_sets = pool.allocate_descriptor_sets(device, layouts);
    if (expected_sets.has_value()) {
        vk_sets = std::move(expected_sets.value());
        this->pools.push_back(std::move(pool));
        pool_origin = &pools.back();
    } else {
        this->full_pools.push_back(std::move(pool));
        pools.emplace_back(this->create_pool(device, max_sets));
        pool_origin = &pools.back();
    }

    std::vector<DescriptorSet> sets{};

    for (auto [set, layout] : std::views::zip(vk_sets, layouts)) {
        sets.emplace_back(set, pool_origin);
    }

    return sets;
}

void DescriptorManager::reset_pools(vk::Device device) {
    for (auto pool : this->pools) {
        pool.reset_pool(device);
    }
}
