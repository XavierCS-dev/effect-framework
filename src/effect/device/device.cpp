#include "effect/device/device.h"
#include "effect/queue/queue_descriptor.h"
#include "effect/swapchain/swapchain.h"
#include "effect/swapchain/swapchain_concept.h"
#include "effect/swapchain/swapchain_desc.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/swapchain/swapchain.h"

using namespace effect;

template <DeviceType D, SwapchainType S> void Device<D, S>::destroy() {
    m_device.destroy();
}

template <DeviceType D, SwapchainType S>
Swapchain<S> Device<D, S>::create_swapchain(SwapchainDesc desc) {
    // TODO: Create swapchain
    auto _ = desc;
    return {};
}

template <DeviceType D, SwapchainType S>
Queue Device<D, S>::create_queue(QueueDesc desc) {
    auto _ = desc;
    return {};
}
namespace effect {

template class Device<api::vulkan::Device, api::vulkan::Swapchain>;

}
