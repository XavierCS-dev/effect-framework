#include "effect/device/device.h"
#include "effect_vulkan/device/device.h"

using namespace effect;

template <DeviceType T> void Device<T>::destroy() { m_device.destroy(); }

namespace effect {

template class Device<api::vulkan::Device>;

}
