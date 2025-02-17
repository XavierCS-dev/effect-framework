#include "descriptor_management.h"
#include "descriptor_pool.h"
#include "descriptor_set.h"
#include "descriptors.h"
#include "effect_debug.h"
#include <ranges>
#include <vector>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>

using namespace effect;

DescriptorPool DescriptorManager::create_pool(vk::Device device,
                                              uint32_t max_sets) {
    return DescriptorPoolBuilder{}
        .set_pool_ratios(this->m_pool_ratios)
        .set_max_sets(max_sets)
        .set_flags(vk::DescriptorPoolCreateFlagBits::eUpdateAfterBind)
        .build(device);
}

std::vector<DescriptorSet> DescriptorManager::allocate_sets(
    vk::Device device, std::span<effect::DescriptorSetLayout> layouts) {
    std::vector<vk::DescriptorSet> vk_sets{};
    effect::DescriptorPool* pool_origin;

    // ISSUE: potential undefined behaviour, only ok because constructor
    // intialises one pool
    auto pool = this->m_pools.back();
    auto max_sets = pool.max_sets() * 2;
    auto expected_sets = pool.allocate_descriptor_sets(device, layouts);
    if (expected_sets.has_value()) {
        vk_sets = std::move(expected_sets.value());
        pool_origin = &this->m_pools.back();
    } else {
        this->m_full_pools.emplace_back(std::move(this->m_pools.back()));
        this->m_pools.pop_back();
        this->m_pools.emplace_back(this->create_pool(device, max_sets));
        pool_origin = &this->m_pools.back();
    }

    std::vector<DescriptorSet> sets{};

    for (auto [set, layout] : std::views::zip(vk_sets, layouts)) {
        sets.emplace_back(effect::DescriptorSet(set, layout, pool_origin));
    }

    return sets;
}

void DescriptorManager::reset_pools(vk::Device device) {
    for (auto pool : this->m_pools) {
        pool.reset_pool(device);
    }
}

template <typename WriteDescriptorType>
void DescriptorManager::write_descriptors(
    std::span<WriteDescriptorType> writes) {
    this->m_writer.write_descriptors_queued(writes);
}

template <typename WriteDescriptorType>
void DescriptorManager::write_descriptors(WriteDescriptorType& write) {
    this->m_writer.write_descriptors_queued(write);
}

template <typename WriteDescriptorType>
void DescriptorManager::write_descriptors_immediate(
    vk::Device device, std::span<WriteDescriptorType> writes) {
    this->m_writer.write_descriptors(device, writes);
}

template <typename WriteDescriptorType>
void DescriptorManager::write_descriptors_immediate(
    vk::Device device, WriteDescriptorType& write) {
    this->m_writer.write_descriptors(device, write);
}

void DescriptorManager::flush_writes(vk::Device device) {
    this->m_writer.flush_queued_writes(device);
}

// Construct manager with at least one pool
DescriptorManager::DescriptorManager(vk::Device device,
                                     std::vector<PoolSizeRatio> pool_ratios)
    : m_pool_ratios{pool_ratios} {
    auto pool = this->create_pool(device, 30);
    this->m_pools.emplace_back(std::move(pool));
}
