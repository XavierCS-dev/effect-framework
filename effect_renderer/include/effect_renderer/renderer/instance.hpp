#ifndef EFFECT_RENDERER_INSTANCE_HPP
#define EFFECT_RENDERER_INSTANCE_HPP

#include "effect_renderer/util/util_macros.hpp"
#include <VkBootstrap.h>
#include <effect_renderer/renderer/instance.hpp>
#include <effect_renderer/util/util_macros.hpp>
#include <memory>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::renderer {

class InstanceBuilder;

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
    friend InstanceBuilder;
    vk::Instance m_instance;
    vkb::Instance m_vkb_instance;
};

} // namespace effect::renderer

#endif
