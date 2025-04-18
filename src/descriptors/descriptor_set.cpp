#include "descriptor_set.h"
#include "descriptor_pool.h"
#include "image.h"
#include "vulkan_handles.h"
#include <vulkan/vulkan_structs.hpp>

using namespace effect;

void DescriptorSet::write_image(uint32_t binding, Image& image,
                                vk::Sampler sampler) {
    auto image_info = vk::DescriptorImageInfo{}
                          .setSampler(sampler)
                          .setImageView(image.image_view())
                          .setImageLayout(image.layout());
    m_descriptor_writes.emplace_back(
        vk::WriteDescriptorSet{}
            .setDstBinding(binding)
            .setDescriptorCount(1)
            .setDescriptorType(vk::DescriptorType::eCombinedImageSampler)
            .setDstSet(m_set)
            .setImageInfo(image_info));
}

void DescriptorSet::update(VulkanHandles& handles) {
    handles.device.updateDescriptorSets(m_descriptor_writes, nullptr);
    m_descriptor_writes.clear();
}

void DescriptorSet::destroy(VulkanHandles& handles, DescriptorPool& pool) {
    handles.device.freeDescriptorSets(pool.pool(), m_set);
    handles.device.destroyDescriptorSetLayout(m_layout);
}
