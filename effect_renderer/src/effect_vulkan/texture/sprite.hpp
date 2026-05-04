#ifndef EFFECT_VULKAN_SPRITE_HPP
#define EFFECT_VULKAN_SPRITE_HPP

#include "effect_common/debug/error.hpp"
#include "effect_renderer/image/image_data.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/image/image.hpp"
#include "effect_vulkan/transfer/transfer_queue.hpp"
#include "vulkan/vulkan.hpp"
#include <expected>
#include <filesystem>
#include <utility>
namespace effect::renderer::vulkan {

struct SpriteDesc {
    const Device& device;
    std::filesystem::path path;
};

class Sprite {
  public:
    Image& image() { return m_image; }
    uint32_t uv_index() { return m_uv_index; }

    Sprite(Image image, ImageData cpu_data)
        : m_image{std::move(image)}, m_cpu_data{std::move(cpu_data)} {}

    static std::expected<Sprite, common::SpriteError> build(SpriteDesc desc);

    Sprite(const Sprite&) = delete;
    Sprite& operator=(const Sprite&) = delete;
    Sprite(Sprite&&) noexcept = default;
    Sprite& operator=(Sprite&&) noexcept = default;
    ~Sprite() = default;

    // load image data to the IMAGE so it can be used. Currently this operation
    // is blocking on the maon thread.
    void load(const Device& device, TransferQueue& queue, uint32_t uv_index);

    void destroy(const Device& device);

  private:
    Image m_image;
    ImageData m_cpu_data;
    uint32_t m_uv_index{0};
};

} // namespace effect::renderer::vulkan

#endif
