#ifndef EFFECT_EFFECT_DESCRIPTORS_H
#define EFFECT_EFFECT_DESCRIPTORS_H

#include "effect/util/bitflags.h"
#include "effect/util/util_macros.h"
#include <bitset>
#include <cmath>
#include <cstdint>
#include <string>
namespace effect {

const uint64_t MAX_FRAMES = 2;

enum class Format {
    R16G16B16A16Sfloat,
    R8G8B8A8Srgb,
    B8G8R8A8Srgb,
    D32Sfloat,
};

enum class PresentMode {
    Unlocked,
    Locked,
};

enum class GraphicsAPI {
    Vulkan,
};

struct Extent2D {
    SETTER(uint32_t, width, width)
    SETTER(uint32_t, height, height)
    uint32_t width{};
    uint32_t height{};
};

struct Extent3D {
    SETTER(uint32_t, width, width)
    SETTER(uint32_t, height, height)
    SETTER(uint32_t, depth, depth)
    uint32_t width{};
    uint32_t height{};
    uint32_t depth{};
};

enum class ColourSpace {
    Srgb,
    Hdr,
    Depth,
};

enum class GPUQueueType {
    Graphics,
    Compute,
};

struct Colour {
    SETTER(float_t, r, r);
    SETTER(float_t, g, g);
    SETTER(float_t, b, b);
    SETTER(float_t, a, a);
    float_t r{};
    float_t g{};
    float_t b{};
    float_t a{};
};

enum class AttachmentLoadOps {
    Load,
    Clear,
};

enum class AttachmentStoreOps {
    Store,
};

struct Offset2D {
    SETTER(int32_t, x, x)
    SETTER(int32_t, y, y)
    int32_t x{};
    int32_t y{};
};

struct Rect2D {
    SETTER(Offset2D, offset, offset)
    SETTER(Extent2D, extent, extent)
    Offset2D offset{};
    Extent2D extent{};
};

enum class ImageUsage { Texture, DrawImage, Depth };

enum class ShaderStage {
    Vertex,
    Fragment,
    Compute,
};

struct ShaderDesc {
    SETTER(std::string, entry_point, name)
    SETTER(ShaderStage, stage, stage)
    SETTER(std ::string, shader_path, path)

    std::string entry_point{};
    ShaderStage stage{};
    std::string shader_path{};
};

enum class PrimitiveTopology {
    TriangleList,
};

enum class PolygonMode {
    Line,
    Fill,
    Point,
};

enum class FrontFace {
    Clockwise,
    CounterClockwise,
};

enum class BlendMode {
    Alpha,
    Additive,
    None,
};

struct Viewport {
    SETTER(float, x, x)
    SETTER(float, y, y)
    SETTER(float, width, width)
    SETTER(float, height, height)
    SETTER(float, min_depth, depth)
    SETTER(float, max_depth, depth)

    float x{};
    float y{};
    float width{};
    float height{};
    float min_depth{};
    float max_depth{};
};

enum class PipelineType {
    Draw,
    PostProcess,
};

enum class RenderAttachmentUsage : uint64_t {
    Present,
    InputAttachment,
    OutputAttachment,
    BIT_FLAGS
};

using RenderAttachmentUsages = BitFlags<RenderAttachmentUsage>;

// using RenderAttachmentUsages = BitFlags<RenderAttachmentUsage>;

// BIT_FLAGS(3, RenderAttachmentUsage)

enum class InputAttachmentType {
    Depth,
    Colour,
};

} // namespace effect

#endif
