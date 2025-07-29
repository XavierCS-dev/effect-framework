#ifndef EFFECT_VULKAN_UTIL_H
#define EFFECT_VULKAN_UTIL_H

#include "effect/descriptors/descriptors.h"
#include "effect/descriptors/pipeline_descriptors.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {
void check_result(vk::Result result, std::string src, bool fatal);

vk::Format as_vulkan(effect::Format format);

VkPresentModeKHR as_vulkan(effect::PresentMode mode);

vk::ImageUsageFlags as_vulkan(effect::ImageUsage usage);

vk::ShaderStageFlagBits as_vulkan(effect::ShaderStage stage);

vk::PrimitiveTopology as_vulkan(effect::PrimitiveTopology topolgy);

vk::PolygonMode as_vulkan(effect::PolygonMode mode);

vk::FrontFace as_vulkan(effect::FrontFace face);

vk::Viewport as_vulkan(effect::Viewport viewport);

vk::PipelineBindPoint as_vulkan(effect::PipelineBindPoint stage);

vk::AttachmentLoadOp as_vulkan(effect::AttachmentLoadOps op);

vk::AttachmentStoreOp as_vulkan(effect::AttachmentStoreOps op);

} // namespace effect::api::vulkan

#endif
