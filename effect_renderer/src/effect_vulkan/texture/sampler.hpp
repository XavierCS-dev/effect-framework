#ifndef EFFECT_VULKAN_SAMPLER_HPP
#define EFFECT_VULKAN_SAMPLER_HPP

#include "effect_vulkan/device/device.hpp"
#include "vulkan/vulkan.hpp"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>

namespace effect::renderer::vulkan {

class GPUResources;

struct SamplerDesc {
    vk::Filter min_filter{};
    vk::Filter mag_filter{};
    vk::SamplerMipmapMode mip_filter{};
};

class Sampler {
  public:
    vk::Sampler sampler() { return m_sampler; }

    explicit Sampler(vk::Sampler sampler) : m_sampler(sampler) {}

    static Sampler build(const Device& device, const SamplerDesc& desc);

    void destroy(const Device& device);

  private:
    friend GPUResources;
    vk::Sampler m_sampler;
};

} // namespace effect::renderer::vulkan

#endif
