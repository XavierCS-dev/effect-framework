#include "descriptor_pool.h"
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

void DescriptorPool::destroy() {
    m_device.freeDescriptorSets(m_pool, m_draw_image_set.set);
    m_device.destroyDescriptorSetLayout(m_draw_image_set.layout);
    m_device.destroyDescriptorPool(m_pool);
}
