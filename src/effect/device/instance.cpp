#include "effect/device/instance.h"
#include "effect/device/instance_concept.h"
#include "effect_vulkan/device/instance.h"

using namespace effect;

template <InstanceType T> void Instance<T>::destroy() { m_instance.destroy(); }

namespace effect {
template class Instance<effect::api::vulkan::Instance>;
}
