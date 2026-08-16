#ifndef EFFECT_RENDERER_IMAGE_DATA_HPP
#define EFFECT_RENDERER_IMAGE_DATA_HPP

#include <cstdint>
#include <filesystem>
namespace effect::renderer {
struct ImageData {
    unsigned char* data;
    int width;
    int height;
    int channels;
}; // namespace effect::renderer

ImageData load_image(std::filesystem::path path, bool force_alpha = false);

} // namespace effect::renderer
#endif
