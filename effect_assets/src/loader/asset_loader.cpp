#include "effect_assets/image/image_data.hpp"
#include "effect_assets/loader/asset_loader.hpp"
#include "stb_image.h"
#include <format>

using namespace effect::assets;

std::expected<ImageData, std::string>
AssetLoader::load_image(std::filesystem::path path,
                        uint32_t force_channel_count) {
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

    return ImageData{data, width, height, channels};
}
