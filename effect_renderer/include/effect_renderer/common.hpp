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

} // namespace effect::renderer

#endif
