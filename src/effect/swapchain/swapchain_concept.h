#ifndef EFFECT_EFFECT_SWAPCHAIN_CONCEPT_H
#define EFFECT_EFFECT_SWAPCHAIN_CONCEPT_H

namespace effect {

template <typename T>
concept SwapchainType = requires(T a) {
    a.destroy();
    a.present();
    a.next_image();
    a.resize();
};

} // namespace effect

#endif
