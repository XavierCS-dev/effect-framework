#include "effect/debug/logger.h"
#include "effect/image/image_data.h"
#include "effect_vulkan/texture/texture_builder.h"
#include "effect_vulkan/texture/texture_pool.h"
#include "effect_vulkan/transfer/data_writer.h"
#include <format>
#include <utility>

using namespace effect::api::vulkan;

void TexturePool::destroy(const Device& device) {
    for (auto& [id, texture] : m_textures) {
        texture.image.destroy(device);
    }
}

const Texture& TexturePool::create_texture(const ImageData& img_data,
                                           const Device& device,
                                           const Queue& queue,
                                           DataWriter& writer) {

    [[unlikely]]
    if (img_data.channels != 8 | img_data.channel_byte_size != 1) {
        effect::log_err("Only 8 channel 1 byte textures are supported!",
                        std::source_location::current(), true);
    }
    auto texture =
        TextureBuilder{}
            .set_extent(vk::Extent2D{static_cast<uint32_t>(img_data.width),
                                     static_cast<uint32_t>(img_data.height)})
            .set_format(vk::Format::eR8G8B8A8Srgb)
            .build(device);

    texture.id = next_id();
    auto id = texture.id;
    writer.write_image_packed(device, texture, img_data, queue,
                              vk::ImageLayout::eShaderReadOnlyOptimal);
    m_textures.insert(
        std::make_pair<TextureID, Texture>(std::move(id), std::move(texture)));
    return m_textures.at(id);
}

void TexturePool::remove_texture(TextureID id, const Device& device) {
    if (m_textures.contains(id)) {
        auto& tex = m_textures.at(id);
        tex.image.destroy(device);
        m_textures.erase(id);
        m_free_ids.emplace_back(id);
    } else {
        effect::log_err(std::format("Attempted to remove texture {} but it "
                                    "does not exist in the pool!",
                                    id),
                        std::source_location::current(), true);
    }
}

TextureID TexturePool::next_id() {
    TextureID id;
    if (m_free_ids.size() > 0) {
        id = m_free_ids.back();
        m_free_ids.pop_back();
    } else {
        id = ++m_current_id;
    }
    return id;
}
