#ifndef EFFECT_VULKAN_GRAPHICS_PIPELINE_HPP
#define EFFECT_VULKAN_GRAPHICS_PIPELINE_HPP

#include "effect_renderer/common.hpp"
#include "effect_vulkan/common.hpp"
#include "vulkan/vulkan.hpp"
#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::renderer::vulkan {

struct DepthAttachmentBinding {
    uint32_t binding{};
    DepthAttachmentID id{};
    GraphicsShaderStage stage{};
};

struct ColourAttachmentBinding {
    uint32_t binding{};
    ColourAttachmentID id{};
    GraphicsShaderStage stage{};
};

struct GraphicsPipelineDesc {
    vk::Format out_attachment_format;
    bool enable_alpha;
    vk::BlendFactor src_colour_factor;
    vk::BlendFactor dst_colour_factor;
    bool enable_depth_testing;
    std::vector<ShaderStage> shaders;
    std::vector<vk::PushConstantRange> push_constant_ranges{};
};

} // namespace effect::renderer::vulkan

#endif
