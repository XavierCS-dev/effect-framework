#include "effect_renderer/image/image_data.hpp"
#include "stb_image.h"

using namespace effect::renderer;

ImageData effect::renderer::load_image(std::filesystem::path path,
                                       bool force_alpha) {
    ImageData img_data{};
    img_data.data = stbi_load(path.c_str(), &img_data.width, &img_data.height,
                              &img_data.channels, force_alpha ? 4 : 0);
    return img_data;
}
