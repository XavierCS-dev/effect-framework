#include "effect/device/instance.h"
#include "effect/device/device.h"
#include "effect/device/instance_concept.h"
#include "effect/queue/queue_concept.h"
#include "effect/swapchain/swapchain_concept.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/device/instance.h"
#include "effect_vulkan/queue/queue.h"
#include "effect_vulkan/swapchain/swapchain.h"

using namespace effect;

template <InstanceType T, DeviceType D, SwapchainType S, QueueType Q>
void Instance<T, D, S, Q>::destroy() {
    m_instance.destroy();
}

template <InstanceType T, DeviceType D, SwapchainType S, QueueType Q>
Device<D, S, Q> Instance<T, D, S, Q>::create_device() {
    auto inner_device = m_instance.create_device();
    return Device<api::vulkan::Device, api::vulkan::Swapchain,
                  api::vulkan::Queue>{std::move(inner_device)};
}

namespace effect {
template class Instance<effect::api::vulkan::Instance,
                        effect::api::vulkan::Device,
                        effect::api::vulkan::Swapchain, api::vulkan::Queue>;
}
