#ifndef EFFECT_VULKAN_COLOUR_ATTACHMENT_HPP
#define EFFECT_VULKAN_COLOUR_ATTACHMENT_HPP

#include "effect_renderer/common.hpp"
#include "effect_vulkan/image/image.hpp"
#include "vulkan/vulkan.hpp"
namespace effect::renderer::vulkan {

struct ColourAttachmentDesc {
    AttachmentScaling scaling_mode{};
    /// Extent is only used if scaling mode is set to none
    vk::Extent3D extent{};
    /// Scale is only used if scaling mode is NOT set to none
    float scale{};
    vk::Format format{};
};

struct ColourAttachment {
    Image image{};
    AttachmentScaling scaling_mode{};
    float scale{};
    vk::Extent3D extent{};
    vk::Format format{};
};

} // namespace effect::renderer::vulkan

#endif
