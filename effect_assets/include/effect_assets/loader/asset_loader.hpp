#ifndef EFFECT_ASSETS_ASSET_LOADER_HPP
#define EFFECT_ASSETS_ASSET_LOADER_HPP

#include "effect_assets/image/image_data.hpp"
#include <expected>
#include <filesystem>
#include <string_view>

namespace effect::assets {
class AssetLoader {
  public:
    static std::expected<ImageData, std::string>
    load_image(std::filesystem::path path, uint32_t force_channel_count);

  private:
};
} // namespace effect::assets

#endif
