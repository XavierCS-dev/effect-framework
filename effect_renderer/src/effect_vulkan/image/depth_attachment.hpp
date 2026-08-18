#ifndef EFFECT_VULKAN_DEPTH_ATTACHMENT_HPP
#define EFFECT_VULKAN_DEPTH_ATTACHMENT_HPP

#include "effect_renderer/common.hpp"
#include "effect_vulkan/image/image.hpp"
namespace effect::renderer::vulkan {

struct DepthAttachmentDesc {
    AttachmentScaling scaling_mode{};
    /// Extent is only used if scaling mode is set to none
    vk::Extent3D extent{};
    /// Scale is only used if scaling mode is NOT set to none
    float scale{};
};

struct DepthAttachment {
    Image image{};
    AttachmentScaling scaling_mode{};
    float scale{};
    vk::Extent3D extent{};
};

} // namespace effect::renderer::vulkan

#endif
