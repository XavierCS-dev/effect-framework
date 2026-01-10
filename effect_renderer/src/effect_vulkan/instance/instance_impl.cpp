#include "VkBootstrap.h"
#include "effect_renderer/renderer/instance.hpp"
#include "effect_vulkan/instance/instance_impl.h"
#include <memory>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::renderer;

void Instance::Impl::destroy() { vkb::destroy_instance(m_vkb_instance); }

vk::Instance Instance::instance() { return m_impl->instance(); }

void Instance::destroy() { m_impl->destroy(); }

Instance::Instance(std::unique_ptr<Instance::Impl> impl)
    : m_impl{std::move(impl)} {}

Instance::Instance(Instance&&) = default;
Instance::~Instance() = default;
