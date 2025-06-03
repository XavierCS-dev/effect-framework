#ifndef EFFECT_EFFECT_INSTANCE_H
#define EFFECT_EFFECT_INSTANCE_H

#include "effect/descriptors/descriptors.h"
#include "effect/device/device.h"
#include "effect/device/device_concept.h"
#include "effect/device/instance_concept.h"
#include "effect/queue/queue_concept.h"
#include "effect/swapchain/swapchain_concept.h"
#include "effect/util/util_macros.h"
#include <memory>

namespace effect {

template <InstanceType I, DeviceType D, SwapchainType S, QueueType Q>
class Instance {
  public:
    GETTER_REF(instance)
    Instance(I instance, GraphicsAPI graphics_api)
        : m_instance{instance}, m_api{graphics_api} {}

    GETTER(api)
    Device<D, S, Q> create_device();
    void destroy();

  private:
    I m_instance;
    GraphicsAPI m_api{};
};

// Choice between defining here.. or in cpp file with template class
// Instance<api::vulkan::Instance>; at the bottom
// if in here..can possibly automate the code generation....

} // namespace effect

#endif
