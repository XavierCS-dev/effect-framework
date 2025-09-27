#include "VkBootstrap.h"
#include "effect/descriptors/device_descriptors.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/device/instance.h"
#include <print>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

void Instance::destroy() { vkb::destroy_instance(m_vkb_instance); }
