#ifndef EFFECT_VULKAN_SWAPCHAIN_H
#define EFFECT_VULKAN_SWAPCHAIN_H

namespace effect::api::vulkan {
class Swapchain {
  public:
    void destroy();
    void present();
    void next_image();
    void resize();
};
} // namespace effect::api::vulkan

#endif
