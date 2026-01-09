#ifndef EFFECT_VULKAN_COMMON_H
#define EFFECT_VULKAN_COMMON_H

#include "effect_renderer/util/util_macros.hpp"
#include <cstdint>
#include <string>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_core.h>

namespace effect::api::vulkan {

enum class BufferType {
    eVertex,
    eIndex,
    eStaging,
    eGeneral,
    eUniform,
};

enum class MaterialType : uint8_t {
    eOpaque,
    eTransparent,
    eColour,
};

struct ShaderStage {
    SETTER(vk::ShaderStageFlagBits, stage, stage)
    SETTER(std::string, path, path)
    SETTER(std::string, entry_point, entry_point)

    vk::ShaderStageFlagBits stage{};
    std::string path{};
    std::string entry_point{};
};

} // namespace effect::api::vulkan

#endif
