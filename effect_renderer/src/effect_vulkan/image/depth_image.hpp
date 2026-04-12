#ifndef EFFECT_VULKAN_DEPTH_IMAGE_HPP
#define EFFECT_VULKAN_DEPTH_IMAGE_HPP

#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/image/image.hpp"
#include "vk_mem_alloc.h"
#include <effect_common/util/util_macros.hpp>
#include <utility>
#include <vulkan/vulkan.hpp>

namespace effect::renderer::vulkan {

struct DepthImageDesc {
    const Device& device;
    vk::Extent2D extent{};
};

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

    static DepthImage build(const DepthImageDesc& desc);
    static Image get_image_only(const Device& device, uint32_t width,
                                uint32_t height);

    DepthImage(const DepthImage&) = delete;
    DepthImage& operator=(const DepthImage) = delete;
    DepthImage(DepthImage&& other)
        : m_image{std::move(other.m_image)},
          m_sampler{std::exchange(other.m_sampler, nullptr)} {}
    DepthImage& operator=(DepthImage&&) = delete;
    ~DepthImage() = default;

    void resize(const Device& device, uint32_t width, uint32_t height);

    void destroy(const Device& device);

  private:
    Image m_image;
    vk::Sampler m_sampler{};
};
} // namespace effect::renderer::vulkan

#endif
