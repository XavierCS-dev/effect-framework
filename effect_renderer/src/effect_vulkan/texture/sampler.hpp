#ifndef EFFECT_VULKAN_SAMPLER_HPP
#define EFFECT_VULKAN_SAMPLER_HPP

#include "vulkan/vulkan.hpp"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>

namespace effect::renderer::vulkan {

class GPUResources;
class Device;

struct SamplerDesc {
    vk::Filter min_filter{};
    vk::Filter mag_filter{};
    vk::SamplerMipmapMode mip_filter{};
    vk::BorderColor border_colour{};
    bool enable_anisotropy{};
};

struct Sampler {
    vk::Sampler sampler;
};

} // namespace effect::renderer::vulkan

#endif
