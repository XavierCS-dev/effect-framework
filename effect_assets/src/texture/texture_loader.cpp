#include "effect_assets/texture/texture_data.hpp"
#include "effect_assets/texture/texture_loader.hpp"
#include "stb_image.h"
#include <format>

using namespace effect::assets;

std::expected<TextureData, std::string>
TextureLoader::from_image(std::filesystem::path path,
                          bool force_channel_count) {
    std::byte* data;
    int width;
    int height;
    int channels;
    data = reinterpret_cast<std::byte*>(stbi_load(
        path.c_str(), &width, &height, &channels, force_channel_count));
    if (data == nullptr) {
        return std::unexpected(
            std::format("Failed to load image with path: {}", path));
    }

    return TextureData{data, width, height, channels};
}
