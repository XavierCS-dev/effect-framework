#include "effect_vulkan/image/image.h"
#include <alloca.h>

using namespace effect::api::vulkan;

void Image::destroy() {
    if (m_allocator != nullptr) {
        vmaFreeMemory(m_allocator, m_allocation);
        m_device.destroyImageView(m_view);
        m_device.destroyImage(m_image);
    }
}
