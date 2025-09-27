#ifndef EFFECT_VULKAN_INSTANCE_H
#define EFFECT_VULKAN_INSTANCE_H

#include "effect/descriptors/device_descriptors.h"
#include "effect/util/util_macros.h"
#include "effect_vulkan/device/device.h"
#include <VkBootstrap.h>
#include <array>
#include <cstdint>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {

class Instance {
  public:
    GETTER(instance)
    GETTER_REF(vkb_instance)

    Instance(vk::Instance instance, vkb::Instance vkb_instance)
        : m_instance{instance}, m_vkb_instance{vkb_instance} {}

    void destroy();

  private:
    vk::Instance m_instance;
    vkb::Instance m_vkb_instance;
};

} // namespace effect::api::vulkan

#endif
