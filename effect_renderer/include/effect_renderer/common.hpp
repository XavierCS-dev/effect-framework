#ifndef EFFECT_RENDERER_COMMON_HPP
#define EFFECT_RENDERER_COMMON_HPP

#include "effect_common/gen_vec/gen_vec.hpp"
#include <cstdint>

namespace effect::renderer {
enum class PresentMode : uint8_t {
    eFifo,
    eMailbox,
    eUnlocked,
};

using SpriteID = common::GenIndex;

struct SpriteAtlasInfo {
    uint32_t sprite_width;
    uint32_t sprite_height;
};

struct SpriteAtlasIndex {
    uint32_t row;
    uint32_t column;
};

enum class CameraType {
    ePerspective,
    eOrthographic,
};

enum class SpriteMode {
    /// Renders with binlinear filter + premultiplied alpha with in shader AA
    ePixel,
    /// Renders with bilinear filter no AA
    eStandard
};

struct Dimensions2D {
    uint32_t width;
    uint32_t height;
};

struct Size2D {
    float width;
    float height;
};

// Coordinate space width and height, currently -1 to 1 in both axis, therefore
// it is 2
const float SCREEN_WIDTH_RELATIVE = 2.0;
const float SCREEN_HEIGHT_RELATIVE = 2.0;

} // namespace effect::renderer

#endif
