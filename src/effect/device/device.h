#ifndef EFFECT_EFFECT_DEVICE_H
#define EFFECT_EFFECT_DEVICE_H

#include "effect/device/device_concept.h"
namespace effect {

template <DeviceType T> class Device {

  public:
    Device(T device) : m_device{device} {}

    void create_pipeline();
    void create_swapchain();
    void create_queue();
    void create_texture();
    void create_pipeline_layout();
    void create_buffer();
    void destroy();
    void destroy_swapchain();
    void destroy_queue();

  private:
    T m_device;
};
} // namespace effect
#endif
