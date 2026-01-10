#ifndef EFFECT_VULKAN_DEPTH_IMAGE_H
#define EFFECT_VULKAN_DEPTH_IMAGE_H

#include "effect_vulkan/device/device.h"
#include "effect_vulkan/image/image.h"
#include "vk_mem_alloc.h"
#include <effect_renderer/util/util_macros.hpp>
#include <utility>
#include <vulkan/vulkan.hpp>

namespace effect::api::vulkan {
class DepthImage {
  public:
    GETTER_REF(sampler)
    GETTER_EMBEDDED(image, image)
    GETTER_EMBEDDED(image, image_view)
    GETTER_EMBEDDED(image, extent)
    GETTER_EMBEDDED(image, subresource_range)
    GETTER_EMBEDDED(image, format)

    DepthImage(Image image, vk::Sampler sampler)
        : m_image{std::move(image)}, m_sampler{sampler} {}

    DepthImage(const DepthImage&) = delete;
    DepthImage& operator=(const DepthImage) = delete;
    DepthImage(DepthImage&& other)
        : m_image{std::move(other.m_image)},
          m_sampler{std::exchange(other.m_sampler, nullptr)} {}
    DepthImage& operator=(DepthImage&&) = delete;
    ~DepthImage() = default;

    void destroy(const Device& device);

  private:
    Image m_image;
    vk::Sampler m_sampler{};
};
} // namespace effect::api::vulkan

#endif
