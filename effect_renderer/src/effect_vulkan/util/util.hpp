#ifndef EFFECT_VULKAN_UTIL_HPP
#define EFFECT_VULKAN_UTIL_HPP

#include "effect_vulkan/common.hpp"
#include "vulkan/vulkan.hpp"
#include <source_location>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::renderer::vulkan {
void check_result(vk::Result result, std::source_location source, bool fatal);

} // namespace effect::renderer::vulkan

#endif
