#ifndef EFFECT_EFFECT_INSTANCE_CONCEPT_H
#define EFFECT_EFFECT_INSTANCE_CONCEPT_H

#include "effect/device/device_concept.h"
namespace effect {

template <typename T>
concept InstanceType = requires(T a) {
    a.destroy();
    { a.create_device() } -> DeviceType;
};

} // namespace effect

#endif
