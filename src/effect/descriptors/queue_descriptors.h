#ifndef EFFECT_EFFECT_QUEUE_DESCRIPTORS_H
#define EFFECT_EFFECT_QUEUE_DESCRIPTORS_H

#include "effect/util/util_macros.h"
namespace effect {

struct QueueDesc {
    SETTER(bool, graphics_queue, enable)

    bool graphics_queue{};
};

} // namespace effect

#endif
