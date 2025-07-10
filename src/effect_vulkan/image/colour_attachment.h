#ifndef EFFECT_VULKAN_COLOUR_ATTACHMENT_H
#define EFFECT_VULKAN_COLOUR_ATTACHMENT_H

#include "effect/descriptors/descriptors.h"
#include "effect/util/util_macros.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {
struct RenderingAttachment {
    SETTER(vk::ImageView, view, view)
    SETTER(vk::ImageLayout, layout, layout)
    SETTER(vk::Image, image, image)
    SETTER(vk::Semaphore, render_semaphore, semphore)
    SETTER(vk::Semaphore, acquire_semaphore, semaphore)
    SETTER(effect::AttachmentLoadOps, load_op, op)
    SETTER(effect::AttachmentStoreOps, store_op, op)
    SETTER(Colour, clear_colour, colour)
    SETTER(RenderingAttachmentUsage, usage, usage)

    vk::ImageView view{};
    vk::ImageLayout layout{};
    vk::Image image{};
    vk::Semaphore render_semaphore{nullptr};
    vk::Semaphore acquire_semaphore{nullptr};
    effect::AttachmentLoadOps load_op{effect::AttachmentLoadOps::Load};
    effect::AttachmentStoreOps store_op{effect::AttachmentStoreOps::Store};
    Colour clear_colour{};
    RenderingAttachmentUsage usage{};

    vk::RenderingAttachmentInfo as_vulkan();
};
} // namespace effect::api::vulkan

#endif
