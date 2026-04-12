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
    eDraw,
    ePostProcess,
    eCompute,
};

} // namespace effect::renderer::vulkan

#endif
