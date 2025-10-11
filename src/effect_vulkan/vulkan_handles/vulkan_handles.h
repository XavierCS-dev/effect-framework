#ifndef EFFECT_VULKAN_VULKAN_HANDLES_H
#define EFFECT_VULKAN_VULKAN_HANDLES_H

#include "VkBootstrap.h"
#include "effect/util/util_macros.h"
#include "vk_mem_alloc.h"
#include <vulkan/vulkan.hpp>

namespace effect::api::vulkan {

class VulkanHandles {
  public:
    GETTER(device)
    GETTER(instance)
    GETTER(allocator)

    vk::Instance destroy();

  private:
    vk::Device m_device;
    vk::PhysicalDevice m_physical_device;
    vk::Instance m_instance;
    vkb::Instance m_vkb_instance;
    vkb::Device m_vkb_device;
    VmaAllocator m_allocator;
};

} // namespace effect::api::vulkan

#endif
