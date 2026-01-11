#include "VkBootstrap.h"
#include "effect_renderer/renderer/instance.hpp"
#include <memory>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::renderer;

void Instance::destroy() { vkb::destroy_instance(m_vkb_instance); }
