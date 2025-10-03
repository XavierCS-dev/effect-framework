#include "VkBootstrap.h"
#include "effect_vulkan/instance/instance.h"
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

void Instance::destroy() { vkb::destroy_instance(m_vkb_instance); }
