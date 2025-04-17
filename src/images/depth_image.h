#ifndef EFFECT_DEPTH_IMAGE_H
#define EFFECT_DEPTH_IMAGE_H

#include "command_pool.h"
#include "image.h"
namespace effect {

class DepthImage {
  public:
    GETTER_EMBEDDED(image, image)
    GETTER_EMBEDDED(image, layout)
    GETTER_EMBEDDED(image, image_view)

    DepthImage(Image image) : m_image{image} {};

    /// Transition to correct format
    void transition(CommandPool& pool);

    void destroy(VulkanHandles& handles, VmaAllocator allocator);

  private:
    Image m_image;
};

} // namespace effect

#endif
