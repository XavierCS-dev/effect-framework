#ifndef EFFECT_VULKAN_COMMON_H
#define EFFECT_VULKAN_COMMON_H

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
    uint32_t sprite_scaling{};
    // calculated component based on current resolution
    float resolution_scaling{};
    bool black_bars{};
};

} // namespace effect::renderer::vulkan

#endif
