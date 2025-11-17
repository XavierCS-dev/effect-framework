#include "effect_vulkan/texture/texture.h"

using namespace effect::api::vulkan;

void Texture::destroy(const Device& device) {
    device.device().destroy(m_sampler);
    m_image.destroy(device);
}
