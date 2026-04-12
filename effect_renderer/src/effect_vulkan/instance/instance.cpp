#include "VkBootstrap.h"
#include "effect_renderer/renderer/instance.hpp"
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::renderer::vulkan;

void Instance::destroy() { vkb::destroy_instance(m_vkb_instance); }
