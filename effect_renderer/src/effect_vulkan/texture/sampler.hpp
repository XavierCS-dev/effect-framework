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
};

class Sampler {
  public:
    vk::Sampler sampler() { return m_sampler; }

    explicit Sampler(vk::Sampler sampler) : m_sampler(sampler) {}

  private:
    friend GPUResources;
    friend Device;
    vk::Sampler m_sampler;
};

} // namespace effect::renderer::vulkan

#endif
