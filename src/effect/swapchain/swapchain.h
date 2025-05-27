#ifndef EFFECT_EFFECT_SWAPCHAIN_H
#define EFFECT_EFFECT_SWAPCHAIN_H

#include "effect/swapchain/swapchain_concept.h"
namespace effect {

template <SwapchainType T> class Swapchain {
  public:
    void next_frame();

  private:
    T m_swapchain;
};
} // namespace effect

#endif
