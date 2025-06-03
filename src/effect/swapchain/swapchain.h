#ifndef EFFECT_EFFECT_SWAPCHAIN_H
#define EFFECT_EFFECT_SWAPCHAIN_H

#include "effect/device/device_concept.h"
#include "effect/queue/queue_concept.h"
#include "effect/swapchain/render_attachment.h"
#include "effect/swapchain/swapchain_concept.h"
namespace effect {

template <DeviceType D, SwapchainType ST, QueueType Q> class Device;

template <SwapchainType S> class Swapchain {
  public:
    Swapchain(S swapchain) : m_swapchain{swapchain} {}

    RenderAttachment next_frame();
    void present();

  private:
    S m_swapchain;
    template <DeviceType D, SwapchainType ST, QueueType Q> friend class Device;
};
} // namespace effect

#endif
