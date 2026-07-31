#ifndef EFFECT_VULKAN_DRAW_IMAGE_HPP
#define EFFECT_VULKAN_DRAW_IMAGE_HPP

#include "effect_common/util/util_macros.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/image/image.hpp"
#include "effect_vulkan/texture/sampler.hpp"
#include "vk_mem_alloc.h"
#include <utility>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::renderer::vulkan {

struct DrawImageDesc {
    std::string name{};
    vk::Extent2D extent{};
    vk::Format format{};
};

struct DrawImageSamplerDesc {
    vk::Filter filter{};
};

class DrawImage {
  public:
    static Image build_image(const Device& device, const DrawImageDesc& desc);
    static Sampler build_sampler(const Device& device,
                                 const DrawImageSamplerDesc& desc);
};

} // namespace effect::renderer::vulkan

#endif
