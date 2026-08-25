#ifndef EFFECT_VULKAN_COMMON_H
#define EFFECT_VULKAN_COMMON_H

#include "glm/ext/vector_float2.hpp"
#include "vulkan/vulkan.hpp"
#include <cstdint>
#include <string>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_core.h>

namespace effect::renderer::vulkan {

enum class BufferType {
    eVertex,
    eIndex,
    eStaging,
    eGeneral,
    eUniform,
};

enum class BufferManagementType {
    eManaged,
    eUnmanaged,
};

enum class MaterialType : uint8_t {
    eOpaque,
    eTransparent,
    eColour,
};

struct ShaderStage {
    vk::ShaderStageFlagBits stage{};
    std::string path{};
    std::string entry_point{};
};

enum class PipelineType {
    eGraphics,
    eCompute,
};

struct PixelScaling {
    uint32_t base_width{};
    uint32_t base_height{};
    float sprite_scaling{};
    // calculated component based on current resolution
    float resolution_scaling{};
    bool black_bars{};
};

enum class ClockwiseRotation : uint32_t {
    eNone = 0,
    eQuarter,
    eHalf,
    eThreeQuarters,
};

struct PixelActor2D {
    glm::vec2 position{};
    glm::vec2 scale{};
    ClockwiseRotation rotation{};
};

struct ViewportInfo {
    vk::Extent2D extent{};
};

namespace Limits {

/// The maximum number of Samplers that can be bound at any given time
const uint32_t MAX_SAMPLERS = 16000;
/// The maximum number of Textures that can be bound at any given time
const uint32_t MAX_TEXTURES = 16000;
/// The maximum number of Colour Attachments that can be bound at any given time
const uint32_t MAX_COLOUR_ATTACHMENTS = 1000;
/// The maximum number of Deoth Attachments that can be bound at any given time
const uint32_t MAX_DEPTH_ATTACHMENTS = 1000;

} // namespace Limits

} // namespace effect::renderer::vulkan

#endif
