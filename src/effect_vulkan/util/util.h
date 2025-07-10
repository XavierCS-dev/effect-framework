#ifndef EFFECT_VULKAN_UTIL_H
#define EFFECT_VULKAN_UTIL_H

#include "effect/descriptors/descriptors.h"
#include "effect/descriptors/pipeline_descriptors.h"
#include "effect_vulkan/image/colour_attachment.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {
void check_result(vk::Result result, std::string src, bool fatal);

vk::Rect2D as_vulkan(Rect2D rect);

vk::RenderingAttachmentInfo as_vulkan(RenderingAttachment attachment);

vk::Format as_vulkan(effect::Format format);

VkPresentModeKHR as_vulkan(effect::PresentMode mode);

vk::Extent2D as_vulkan(effect::Extent2D extent);

vk::Extent3D as_vulkan(effect::Extent3D extent);

vk::ImageUsageFlags as_vulkan(effect::ImageUsage usage);

vk::ShaderStageFlagBits as_vulkan(effect::ShaderStage stage);

vk::PrimitiveTopology as_vulkan(effect::PrimitiveTopology topolgy);

vk::PolygonMode as_vulkan(effect::PolygonMode mode);

vk::FrontFace as_vulkan(effect::FrontFace face);

vk::Viewport as_vulkan(effect::Viewport viewport);

vk::PipelineBindPoint as_vulkan(effect::PipelineBindPoint stage);

} // namespace effect::api::vulkan

#endif
