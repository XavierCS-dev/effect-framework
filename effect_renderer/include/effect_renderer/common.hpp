#ifndef EFFECT_RENDERER_COMMON_HPP
#define EFFECT_RENDERER_COMMON_HPP

#include "effect_common/gen_vec/gen_vec.hpp"
#include "vulkan/vulkan.hpp"
#include <array>
#include <cstdint>
#include <string_view>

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

struct Offset2D {
    int32_t x;
    int32_t y;
};

struct Extent2D {
    int32_t width;
    int32_t height;
};

struct Rect2D {
    Offset2D offset;
    Extent2D extent;
};

struct Viewport {
    float x;
    float y;
    float width;
    float height;
    float min_depth;
    float max_depth;
};

struct ImageID {
    common::GenIndex idx{};
};

struct BufferID {
    common::GenIndex idx{};
};

struct PipelineID {
    common::GenIndex idx{};
};

struct SamplerID {
    common::GenIndex idx{};
};

struct DescriptorSetID {
    common::GenIndex idx{};
};

struct RGColourAttachment {
    common::GenIndex idx{};
};

struct RGDepthAttachment {
    common::GenIndex idx{};
};

struct RGBuffer {
    common::GenIndex idx{};
};

struct RGGraphicsPipeline {
    common::GenIndex idx{};
};

enum class AttachmentScaling {
    eNone,
    eLockToViewport,
    eLockToSwapchain,
};

struct ColourAttachmentID {
    common::GenIndex idx{};
};

struct DepthAttachmentID {
    common::GenIndex idx{};
};

struct GraphicsPipelineID {
    common::GenIndex idx{};
};

struct TransferPipelineID {
    common::GenIndex idx{};
};

struct ComputePipelineID {
    common::GenIndex idx{};
};

enum class GraphicsShaderStage : uint32_t {
    eVertex,
    eFragment,
    eVertexAndFragment,
};

struct GraphicsPipelineAttachmentSetID {
    common::GenIndex idx{};
};

const uint32_t COLOUR_ATTACHMENT_BINDING = 0;
const uint32_t DEPTH_ATTACHMENT_BINDING = 1;
const uint32_t SAMPLER_BINDING = 0;
const uint32_t IMAGE_BINDING = 1;

using GlobalGraphicsDescriptors = std::array<vk::DescriptorSet, 2>;

} // namespace effect::renderer

#endif
