#ifndef EFFECT_VULKAN_FRAME_BUILDER_H
#define EFFECT_VULKAN_FRAME_BUILDER_H

#include "effect_vulkan/device/device.h"
#include "effect_vulkan/frame/frame.h"
#include "effect_vulkan/queue/queue.h"
namespace effect::api::vulkan {

class FrameBuilder {
  public:
    Frame build(const Device& device, const Queue& queue);

  private:
};

} // namespace effect::api::vulkan
#endif
