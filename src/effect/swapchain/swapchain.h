#ifndef EFFECT_EFFECT_SWAPCHAIN_H
#define EFFECT_EFFECT_SWAPCHAIN_H

#include "effect/swapchain/render_attachment.h"
#include "effect/swapchain/swapchain_concept.h"
namespace effect {

template <SwapchainType S> class Swapchain {
  public:
    RenderAttachment next_frame();
    void present();

  private:
    S m_swapchain;
};
} // namespace effect

#endif
