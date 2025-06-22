#ifndef EFFECT_VULKAN_UTIL_H
#define EFFECT_VULKAN_UTIL_H

#include "effect/descriptors/descriptors.h"
#include "effect_vulkan/image/colour_attachment.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {
void check_result(vk::Result result, std::string src, bool fatal);

vk::Rect2D as_vulkan(Rect2D rect);

vk::RenderingAttachmentInfo as_vulkan(ColourAttachment attachment);

vk::Format as_vulkan(effect::Format format);

VkPresentModeKHR as_vulkan(effect::PresentMode mode);

vk::Extent2D as_vulkan(effect::Extent2D extent);

vk::Extent3D as_vulkan(effect::Extent3D extent);

vk::ImageUsageFlags as_vulkan(effect::ImageUsage usage);

} // namespace effect::api::vulkan

#endif
