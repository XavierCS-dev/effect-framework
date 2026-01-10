#ifndef EFFECT_RENDERER_IMAGE_DATA_HPP
#define EFFECT_RENDERER_IMAGE_DATA_HPP

#include <cstdint>
namespace effect::renderer {
struct ImageData {
    unsigned char* data;
    int width;
    int height;
    int channels;
    uint8_t channel_byte_size;
};
} // namespace effect::renderer

#endif
