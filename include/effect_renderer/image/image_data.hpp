#ifndef EFFECT_IMAGE_DATA_H
#define EFFECT_IMAGE_DATA_H

#include <cstdint>
namespace effect {
struct ImageData {
    unsigned char* data;
    int width;
    int height;
    int channels;
    uint8_t channel_byte_size;
};
} // namespace effect

#endif
