#ifndef EFFECT_VULKAN_DRAW_IMAGE_H
#define EFFECT_VULKAN_DRAW_IMAGE_H

#include "effect/util/util_macros.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/image/image.h"
#include "vk_mem_alloc.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {
class DrawImage {
  public:
    GETTER_REF(sampler)
    GETTER_EMBEDDED(image, image)
    GETTER_EMBEDDED(image, image_view)
    GETTER_EMBEDDED(image, extent)
    GETTER_EMBEDDED(image, subresource_range)
    GETTER_EMBEDDED(image, format)

    DrawImage(Image image, vk::Sampler sampler)
        : m_image{image}, m_sampler{sampler} {}

    void destroy(const Device& device);

  private:
    Image m_image;
    vk::Sampler m_sampler{};
};
} // namespace effect::api::vulkan

#endif
