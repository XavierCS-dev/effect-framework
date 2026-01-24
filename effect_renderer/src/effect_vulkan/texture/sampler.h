#ifndef EFFECT_VULKAN_SAMPLER_H
#define EFFECT_VULKAN_SAMPLER_H

#include "vulkan/vulkan.hpp"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>

namespace effect::api::vulkan {
struct SamplerInfo {
    vk::Filter min_filter{};
    vk::Filter mag_filter{};
    vk::SamplerMipmapMode mip_filter{};
};
} // namespace effect::api::vulkan

#endif
