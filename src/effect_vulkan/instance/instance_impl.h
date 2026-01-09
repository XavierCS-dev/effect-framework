#ifndef EFFECT_VULKAN_INSTANCE_IMPL_H
#define EFFECT_VULKAN_INSTANCE_IMPL_H

#include "effect_renderer/util/util_macros.hpp"
#include <VkBootstrap.h>
#include <effect_renderer/renderer/instance.hpp>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::renderer {

class InstanceBuilder;

class Instance::Impl {
  public:
    GETTER(instance)
    GETTER_REF(vkb_instance)

    Impl(vk::Instance instance, vkb::Instance vkb_instance)
        : m_instance{instance}, m_vkb_instance{vkb_instance} {}

    Impl(const Impl&) = delete;
    Impl& operator=(const Impl&) = delete;
    Impl(Impl&& other) noexcept
        : m_instance{std::exchange(other.m_instance, nullptr)},
          m_vkb_instance{std::exchange(other.m_vkb_instance, {})} {}
    Impl& operator=(Instance&&) = delete;
    ~Impl() = default;

    void destroy();

  private:
    friend InstanceBuilder;
    vk::Instance m_instance;
    vkb::Instance m_vkb_instance;
};

} // namespace effect::renderer

#endif
