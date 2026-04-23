#include "effect_common/debug/error.hpp"
#include "effect_renderer/common.hpp"
#include "effect_renderer/image/image_data.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/texture/sprite_registry.hpp"
#include "stb_image.h"
#include <string>

using namespace effect::renderer::vulkan;

std::expected<effect::renderer::SpriteID, effect::common::SpriteError>
SpriteRegistry::load_sprite(std::filesystem::path path, std::string name) {
    Sprite sprite{};
    sprite.img_data.data =
        stbi_load(path.c_str(), &sprite.img_data.width, &sprite.img_data.height,
                  &sprite.img_data.channels, 4);
    if (sprite.img_data.data == nullptr) {
        return std::unexpected("Failed to load image file");
    }
    auto sprite_id = m_sprite_indices.insert(sprite);
    m_sprite_ids.insert({name, sprite_id});
    return sprite_id;
}

std::expected<void, effect::common::SpriteError>
SpriteRegistry::unload_sprite(std::string sprite) {
    if (m_sprite_ids.contains(sprite)) {
        auto& sprite_id = m_sprite_ids.at(sprite);
        auto& sprite_data = m_sprite_indices.get(sprite_id).value().get();
        stbi_image_free(sprite_data.img_data.data);
        m_sprite_indices.pop(sprite_id);
        m_sprite_ids.erase(sprite);
        return {};
    }

    return std::unexpected("Sprite does not exist");
}

void SpriteRegistry::destroy(const Device& device) {
    m_sprite_set.destroy(device);
}
