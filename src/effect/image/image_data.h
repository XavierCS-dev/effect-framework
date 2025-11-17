#ifndef EFFECT_IMAGE_DATA_H
#define EFFECT_IMAGE_DATA_H

namespace effect {
struct ImageData {
    unsigned char* data;
    int width;
    int height;
    int channels;
};
} // namespace effect

#endif
