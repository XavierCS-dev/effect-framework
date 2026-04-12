#ifndef EFFECT_VULKAN_DRAW_IMAGE_HPP
#define EFFECT_VULKAN_DRAW_IMAGE_HPP

#include "effect_common/util/util_macros.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/image/image.hpp"
#include "vk_mem_alloc.h"
#include <utility>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::renderer::vulkan {

struct DrawImageDesc {
    const Device& device;
    vk::Extent2D extent{};
    vk::Format format{};
    vk::Filter filter{};
};

class DrawImage {
  public:
    GETTER_REF(sampler)
    GETTER_EMBEDDED(image, image)
    GETTER_EMBEDDED(image, image_view)
    GETTER_EMBEDDED(image, extent)
    GETTER_EMBEDDED(image, subresource_range)
    GETTER_EMBEDDED(image, format)

    DrawImage(Image image, vk::Sampler sampler)
        : m_image{std::move(image)}, m_sampler{sampler} {}

    static DrawImage build(const DrawImageDesc& desc);
    static Image get_image_only(const Device& device, uint32_t width,
                                uint32_t height);

    DrawImage(const DrawImage&) = delete;
    DrawImage& operator=(const DrawImage&) = delete;
    DrawImage(DrawImage&& other) noexcept
        : m_image{std::move(other.m_image)},
          m_sampler{std::exchange(other.m_sampler, nullptr)} {}
    ~DrawImage() = default;

    void resize(const Device& device, uint32_t width, uint32_t height);

    void destroy(const Device& device);

  private:
    DrawImage& operator=(DrawImage&& other) {
        std::swap(m_image, other.m_image);
        std::swap(m_sampler, other.m_sampler);
        return *this;
    }
    Image m_image;
    vk::Sampler m_sampler{};
};

} // namespace effect::renderer::vulkan

#endif
