#ifndef EFFECT_RENDERER_INSTANCE_HPP
#define EFFECT_RENDERER_INSTANCE_HPP

#include "effect_common/util/util_macros.hpp"
#include <VkBootstrap.h>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::renderer {

class InstanceBuilder;

struct InstanceDesc {
    std::string app_name{};
    bool debug{};
};

class Instance {
  public:
    GETTER(instance)
    GETTER_REF(vkb_instance)

    Instance(vk::Instance instance, vkb::Instance vkb_instance)
        : m_instance{instance}, m_vkb_instance{vkb_instance} {}

    static Instance build(const InstanceDesc& desc);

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
