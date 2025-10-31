#ifndef EFFECT_VULKAN_COMMON_H
#define EFFECT_VULKAN_COMMON_H

namespace effect::api::vulkan {

enum class BufferType {
    eVertex,
    eVertexDirect,
    eIndex,
    eIndexDirect,
    eStaging,
};

}

#endif
