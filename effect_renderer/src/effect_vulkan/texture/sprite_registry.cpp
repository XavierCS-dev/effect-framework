#include "effect_common/debug/error.hpp"
#include "effect_renderer/common.hpp"
#include "effect_renderer/image/image_data.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/texture/sprite_registry.hpp"
#include "stb_image.h"
#include <expected>
#include <string>
#include <utility>

using namespace effect::renderer::vulkan;

std::expected<effect::renderer::SpriteID, effect::common::SpriteError>
SpriteRegistry::load_sprite(const Device& device, std::filesystem::path path,
                            std::string name) {
    auto sprite = Sprite::build({.device = device, .path = path});
    if (!sprite) {
        return std::unexpected(sprite.error());
    }
    auto sprite_id = m_sprite_indices.insert(std::move(sprite.value()));
    m_sprite_ids.insert({name, sprite_id});
    return sprite_id;
}

std::expected<void, effect::common::SpriteError>
SpriteRegistry::unload_sprite(const Device& device, std::string sprite) {
    if (m_sprite_ids.contains(sprite)) {
        auto& sprite_id = m_sprite_ids.at(sprite);
        auto& sprite_data = m_sprite_indices.get(sprite_id).value().get();
        sprite_data.destroy(device);
        m_sprite_indices.pop(sprite_id);
        m_sprite_ids.erase(sprite);
        return {};
    }

    return std::unexpected("Sprite does not exist");
}

void SpriteRegistry::destroy(const Device& device) {
    m_sprite_set.destroy(device);
}
