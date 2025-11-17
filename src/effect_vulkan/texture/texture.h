#ifndef EFFECT_VULKAN_TEXTURE_H
#define EFFECT_VULKAN_TEXTURE_H

#include "effect_vulkan/image/image.h"
namespace effect::api::vulkan {

// This class likely won't be around for long
class Texture {
  public:
    GETTER_REF(sampler)
    GETTER_EMBEDDED(image, image)
    GETTER_EMBEDDED(image, image_view)
    GETTER_EMBEDDED(image, extent)
    GETTER_EMBEDDED(image, subresource_range)
    GETTER_EMBEDDED(image, format)

    Texture(Image image, vk::Sampler sampler)
        : m_image{std::move(image)}, m_sampler{sampler} {}

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;
    Texture(Texture&& other) noexcept
        : m_image{std::move(other.m_image)},
          m_sampler{std::exchange(other.m_sampler, nullptr)} {}
    Texture& operator=(Texture&&) = delete;
    ~Texture() = default;

    void destroy(const Device& device);

  private:
    Image m_image;
    vk::Sampler m_sampler;
};
} // namespace effect::api::vulkan

#endif
