#include "image.h"
#include "vulkan_handles.h"

using namespace effect;

void Image::destroy(VulkanHandles& handles, VmaAllocator allocator) {
    handles.device.destroyImageView(this->m_image_view);
    vmaDestroyImage(allocator, this->m_image, this->m_allocation);
}
