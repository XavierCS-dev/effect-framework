#ifndef EFFECT_VULKAN_SAMPLER_HPP
#define EFFECT_VULKAN_SAMPLER_HPP

#include "vulkan/vulkan.hpp"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>

namespace effect::renderer::vulkan {
struct SamplerDesc {
    vk::Filter min_filter{};
    vk::Filter mag_filter{};
    vk::SamplerMipmapMode mip_filter{};
};
} // namespace effect::renderer::vulkan

#endif
