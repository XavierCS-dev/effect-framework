#ifndef EFFECT_VULKAN_SPRITE_REGISTRY_HPP
#define EFFECT_VULKAN_SPRITE_REGISTRY_HPP

#include "effect_common/debug/error.hpp"
#include "effect_common/gen_vec/gen_vec.hpp"
#include "effect_common/util/id_gen.hpp"
#include "effect_renderer/common.hpp"
#include "effect_renderer/image/image_data.hpp"
#include <expected>
#include <filesystem>
#include <string>
#include <unordered_map>

namespace effect::renderer::vulkan {

struct Sprite {
    ImageData img_data;
};

class SpriteRegistry {
  public:
    std::expected<SpriteID, common::SpriteError>
    load_sprite(std::filesystem::path path, std::string name);

    std::expected<void, common::SpriteError> unload_sprite(std::string sprite);

  private:
    std::unordered_map<std::string, SpriteID> m_sprite_ids{};
    common::GenVec<Sprite> m_sprite_indices{};
};

} // namespace effect::renderer::vulkan

#endif
