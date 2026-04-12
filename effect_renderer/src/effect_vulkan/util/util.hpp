#ifndef EFFECT_VULKAN_UTIL_HPP
#define EFFECT_VULKAN_UTIL_HPP

#include "effect_vulkan/common.hpp"
#include "vulkan/vulkan.hpp"
#include <effect_renderer/primitives/model_data.hpp>
#include <source_location>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::renderer::vulkan {
void check_result(vk::Result result, std::source_location source, bool fatal);
vk::Filter get_filter(renderer::ModelFilter filter);
vk::SamplerMipmapMode get_sampler_filter(renderer::ModelFilter filter);

} // namespace effect::renderer::vulkan

#endif
