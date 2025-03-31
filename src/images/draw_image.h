#ifndef EFFECT_DRAW_IMAGE_H
#define EFFECT_DRAW_IMAGE_H

#include "command_pool.h"
#include "image.h"
#include "util_macros.h"
#include "vma.h"
#include "vulkan_handles.h"
namespace effect {

class DrawImage {
  public:
    GETTER_EMBEDDED(image, image)
    GETTER_EMBEDDED(image, layout)
    GETTER_EMBEDDED(image, extent)
    GETTER_EMBEDDED(image, image_view)
    Image& inner();

    DrawImage(Image image) : m_image{image} {}

    void to_general_image(CommandPool& pool);
    void to_render_attachment_out(CommandPool& pool);
    void to_transfer_src(CommandPool& pool);

    void destroy(VulkanHandles& handles, VmaAllocator allocator);

  private:
    Image m_image;
};

} // namespace effect

#endif
