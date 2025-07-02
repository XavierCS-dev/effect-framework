#include "descriptor_pool.h"
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

DescriptorPool DescriptorPoolBuilder::build(vk::Device device) {
    auto pool_size_input_attachment =
        vk::DescriptorPoolSize{}
            .setType(vk::DescriptorType::eInputAttachment)
            .setDescriptorCount(2);
    std::vector<vk::DescriptorPoolSize> pool_sizes = {
        pool_size_input_attachment};
    auto pool_info =
        vk::DescriptorPoolCreateInfo{}
            .setPoolSizes(pool_sizes)
            .setMaxSets(3)
            .setFlags(vk::DescriptorPoolCreateFlagBits::eUpdateAfterBind |
                      vk::DescriptorPoolCreateFlagBits::eFreeDescriptorSet);
    auto pool = device.createDescriptorPool(pool_info);

    auto draw_image_binding =
        vk::DescriptorSetLayoutBinding{}
            .setBinding(0)
            .setDescriptorCount(1)
            .setDescriptorType(vk::DescriptorType::eInputAttachment)
            .setStageFlags(vk::ShaderStageFlagBits::eFragment);

    auto layout_info =
        vk::DescriptorSetLayoutCreateInfo{}
            .setBindings(draw_image_binding)
            .setFlags(
                vk::DescriptorSetLayoutCreateFlagBits::eUpdateAfterBindPool);
    auto draw_image_descriptor_layout =
        device.createDescriptorSetLayout(layout_info);

    auto allocate_info = vk::DescriptorSetAllocateInfo{}
                             .setDescriptorPool(pool)
                             .setDescriptorSetCount(1)
                             .setSetLayouts(draw_image_descriptor_layout);
    auto allocated_sets = device.allocateDescriptorSets(allocate_info);
    auto draw_image_set =
        DescriptorSet{allocated_sets[0], vk::DescriptorType::eInputAttachment,
                      draw_image_descriptor_layout};

    return DescriptorPool{device, pool, draw_image_set};
}

void DescriptorPool::update_draw_image(vk::DescriptorImageInfo image_info) {
    auto descriptor_write = vk::WriteDescriptorSet{}
                                .setDstSet(m_draw_image_set.set)
                                .setDstBinding(0)
                                .setDstArrayElement(0)
                                .setDescriptorCount(1)
                                .setDescriptorType(m_draw_image_set.type)
                                .setImageInfo(image_info);
    m_device.updateDescriptorSets(descriptor_write, nullptr);
}

void DescriptorPool::destroy() {
    m_device.freeDescriptorSets(m_pool, m_draw_image_set.set);
    m_device.destroyDescriptorSetLayout(m_draw_image_set.layout);
    m_device.destroyDescriptorPool(m_pool);
}
