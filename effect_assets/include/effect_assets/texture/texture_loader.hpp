#ifndef EFFECT_ASSETS_TEXTURE_LOADER_HPP
#define EFFECT_ASSETS_TEXTURE_LOADER_HPP

#include "effect_assets/texture/texture_data.hpp"
#include <expected>
#include <filesystem>
#include <string_view>

namespace effect::assets {
class TextureLoader {
  public:
    static std::expected<TextureData, std::string>
    from_image(std::filesystem::path path, bool force_channel_count);

  private:
};
} // namespace effect::assets

#endif
