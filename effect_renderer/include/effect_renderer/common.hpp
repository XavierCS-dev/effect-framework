#ifndef EFFECT_RENDERER_COMMON_HPP
#define EFFECT_RENDERER_COMMON_HPP

#include <cstdint>

namespace effect::renderer {
enum class PresentMode : uint8_t {
    eFifo,
    eMailbox,
    eUnlocked,
};

using SpriteID = uint64_t;

struct SpriteAtlasInfo {
    uint32_t sprite_width;
    uint32_t sprite_height;
};

struct SpriteAtlasIndex {
    uint32_t row;
    uint32_t column;
};

} // namespace effect::renderer

#endif
