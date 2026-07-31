#include "effect_common/debug/logger.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/texture/sampler.hpp"

using namespace effect::renderer::vulkan;

Sampler Sampler::build(const Device& device, const SamplerDesc& desc) {
    auto sampler_info =
        vk::SamplerCreateInfo{} // What to do when more fragments than texels
            .setMagFilter(desc.mag_filter)
            // what to do when more texels than fragments
            .setMinFilter(desc.min_filter)
            .setMipmapMode(desc.mip_filter)
            .setAddressModeU(vk::SamplerAddressMode::eClampToBorder)
            .setAddressModeV(vk::SamplerAddressMode::eClampToBorder)
            .setAddressModeW(vk::SamplerAddressMode::eClampToBorder)
            .setMipLodBias(0)
            // don't think it makes sense for a draw image
            .setAnisotropyEnable(false)
            .setMaxAnisotropy(0)
            .setCompareEnable(false)
            .setCompareOp(vk::CompareOp::eNever)
            .setMinLod(0)
            .setMaxLod(0)
            .setBorderColor(vk::BorderColor::eFloatOpaqueBlack)
            .setUnnormalizedCoordinates(false);
    auto sampler = device.device().createSampler(sampler_info);
    if (sampler == nullptr) {
        effect::log_err("Unable to create sampler",
                        std::source_location::current(), true);
    }

    return Sampler{sampler};
}
