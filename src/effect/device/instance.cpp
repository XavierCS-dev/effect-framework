#include "effect/device/instance.h"
#include "effect/device/device.h"
#include "effect/device/instance_concept.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/device/instance.h"

using namespace effect;

template <InstanceType T, DeviceType D> void Instance<T, D>::destroy() {
    m_instance.destroy();
}

template <InstanceType T, DeviceType D>
Device<D> Instance<T, D>::create_device() {
    auto inner_device = m_instance.create_device();
    return Device<api::vulkan::Device>{std::move(inner_device)};
}

namespace effect {
template class Instance<effect::api::vulkan::Instance,
                        effect::api::vulkan::Device>;
}
