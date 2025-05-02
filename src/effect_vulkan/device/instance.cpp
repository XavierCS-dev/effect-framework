#include "effect_vulkan/device/instance.h"
#include "VkBootstrap.h"
#include <cstdint>
#include <print>
#include <vulkan/vulkan_core.h>

using namespace effect::api::vulkan;

void Instance::destroy() { vkb::destroy_instance(vkb_instance); }
