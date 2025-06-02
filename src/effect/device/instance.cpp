#include "effect/device/instance.h"
#include "effect/device/device.h"
#include "effect/device/instance_concept.h"
#include "effect/swapchain/swapchain_concept.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/device/instance.h"
#include "effect_vulkan/swapchain/swapchain.h"

using namespace effect;

template <InstanceType T, DeviceType D, SwapchainType S>
void Instance<T, D, S>::destroy() {
    m_instance.destroy();
}

template <InstanceType T, DeviceType D, SwapchainType S>
Device<D, S> Instance<T, D, S>::create_device() {
    auto inner_device = m_instance.create_device();
    return Device<api::vulkan::Device, api::vulkan::Swapchain>{
        std::move(inner_device)};
}

namespace effect {
template class Instance<effect::api::vulkan::Instance,
                        effect::api::vulkan::Device,
                        effect::api::vulkan::Swapchain>;
}
