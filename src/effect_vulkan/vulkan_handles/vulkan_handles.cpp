#include "VkBootstrap.h"
#include "effect_vulkan/vulkan_handles/vulkan_handles.h"
#include <vulkan/vulkan_handles.hpp>

using namespace effect::api::vulkan;

vk::Instance VulkanHandles::destroy() {
    vmaDestroyAllocator(m_allocator);
    m_device.destroy();
    vkb::destroy_debug_utils_messenger(m_instance,
                                       m_vkb_instance.debug_messenger);
    return m_instance;
}
