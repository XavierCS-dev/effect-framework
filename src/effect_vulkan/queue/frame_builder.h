#ifndef EFFECT_VULKAN_FRAME_BUILDER_H
#define EFFECT_VULKAN_FRAME_BUILDER_H

#include "effect/util/util_macros.h"
#include "effect_vulkan/queue/frame.h"
namespace effect::api::vulkan {

// Vulkan only, hence it is kept here
struct FrameDesc {
    SETTER(uint32_t, queue_family, index)
    uint32_t queue_family;
};

class FrameBuilder {
  public:
    SETTER(FrameDesc, desc, desc)

    FrameDesc desc{};
    Frame build(vk::Device device);

  private:
};

} // namespace effect::api::vulkan
#endif
