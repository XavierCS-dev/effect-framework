#include "effect/device/device.h"
#include "effect/device/instance_concept.h"
#include "effect/queue/queue_concept.h"
#include "effect/queue/queue_descriptor.h"
#include "effect/swapchain/swapchain.h"
#include "effect/swapchain/swapchain_concept.h"
#include "effect/swapchain/swapchain_desc.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/device/instance.h"
#include "effect_vulkan/queue/queue.h"
#include "effect_vulkan/swapchain/swapchain.h"

using namespace effect;

template <DeviceType D, SwapchainType S, QueueType Q>
void Device<D, S, Q>::destroy() {
    m_device.destroy();
}

template <DeviceType D, SwapchainType S, QueueType Q>
void Device<D, S, Q>::destroy_swapchain(Swapchain<S>& swapchain) {
    swapchain.m_swapchain.destroy();
}

template <DeviceType D, SwapchainType S, QueueType Q>
Swapchain<S> Device<D, S, Q>::create_swapchain(SwapchainDesc desc) {
    return {m_device.create_swapchain(desc)};
}

template <DeviceType D, SwapchainType S, QueueType Q>
Queue<Q> Device<D, S, Q>::create_queue(QueueDesc desc) {

    return m_device.create_queue(desc);
}

template <DeviceType D, SwapchainType S, QueueType Q>
void Device<D, S, Q>::destroy_queue(Queue<Q>& queue) {
    queue.destroy();
}

namespace effect {

template class Device<api::vulkan::Device, api::vulkan::Swapchain,
                      api::vulkan::Queue>;

}
