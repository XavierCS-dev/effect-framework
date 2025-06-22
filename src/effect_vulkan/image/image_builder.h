#ifndef EFFECT_VULKAN_IMAGE_BUILDER_H
#define EFFECT_VULKAN_IMAGE_BUILDER_H

#include "effect/descriptors/image_descriptors.h"
#include "effect/util/util_macros.h"
#include "effect_vulkan/image/image.h"
namespace effect::api::vulkan {

class ImageBuilder {
  public:
    SETTER(ImageDesc, desc, desc)
    ImageDesc desc;

    Image build(vk::Device device, VmaAllocator allocator);

  private:
};

} // namespace effect::api::vulkan

#endif
