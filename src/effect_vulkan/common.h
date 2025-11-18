#ifndef EFFECT_VULKAN_COMMON_H
#define EFFECT_VULKAN_COMMON_H

#include <cstdint>
namespace effect::api::vulkan {

enum class BufferType {
    eVertex,
    eVertexDirect,
    eIndex,
    eIndexDirect,
    eStaging,
};

using TextureID = uint32_t;

} // namespace effect::api::vulkan

#endif
