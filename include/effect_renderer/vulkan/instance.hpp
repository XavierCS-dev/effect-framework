#ifndef EFFECT_VULKAN_INSTANCE_H
#define EFFECT_VULKAN_INSTANCE_H

#include "effect/util/util_macros.h"
#include <VkBootstrap.h>
#include <utility>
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

    Instance(const Instance&) = delete;
    Instance& operator=(const Instance&) = delete;
    Instance(Instance&& other) noexcept
        : m_instance{std::exchange(other.m_instance, nullptr)},
          m_vkb_instance{std::exchange(other.m_vkb_instance, {})} {}
    Instance& operator=(Instance&&) = delete;
    ~Instance() = default;

    void destroy();

  private:
    vk::Instance m_instance;
    vkb::Instance m_vkb_instance;
};

} // namespace effect::api::vulkan

#endif
