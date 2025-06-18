#ifndef EFFECT_VULKAN_RENDER_ATTACHMENT_H
#define EFFECT_VULKAN_RENDER_ATTACHMENT_H

#include "effect/util/util_macros.h"
#include "effect_vulkan/image/image.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {

struct RenderAttachment {
    SETTER(Image, render_image, image)
    SETTER(vk::Semaphore, render_semaphore, semaphore)

    Image render_image;
    vk::Semaphore render_semaphore{nullptr};
};

} // namespace effect::api::vulkan

#endif
