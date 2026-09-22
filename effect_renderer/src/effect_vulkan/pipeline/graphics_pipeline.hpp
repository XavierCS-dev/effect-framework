#ifndef EFFECT_VULKAN_GRAPHICS_PIPELINE_HPP
#define EFFECT_VULKAN_GRAPHICS_PIPELINE_HPP

#include "effect_renderer/common.hpp"
#include "effect_vulkan/common.hpp"
#include "vulkan/vulkan.hpp"
#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::renderer::vulkan {

struct PipelineBlendDesc {
    bool enable_blending{};
    vk::BlendFactor src_colour_factor{};
    vk::BlendFactor dst_colour_factor{};
    bool enable_alpha{};
    vk::BlendFactor src_alpha_factor{};
    vk::BlendFactor dst_alpha_factor{};

    static consteval PipelineBlendDesc defaults_alpha() {
        return PipelineBlendDesc{
            .enable_blending = true,
            .src_colour_factor = vk::BlendFactor::eSrcAlpha,
            .dst_colour_factor = vk::BlendFactor::eOneMinusSrcAlpha,
            .enable_alpha = true,
            .src_alpha_factor = vk::BlendFactor::eSrcAlpha,
            .dst_alpha_factor = vk::BlendFactor::eOneMinusSrcAlpha};
    }
    static consteval PipelineBlendDesc defaults() {
        return PipelineBlendDesc{
            .enable_blending = true,
            .src_colour_factor = vk::BlendFactor::eSrcAlpha,
            .dst_colour_factor = vk::BlendFactor::eOneMinusSrcAlpha,
            .enable_alpha = false,
            .src_alpha_factor = vk::BlendFactor::eSrcAlpha,
            .dst_alpha_factor = vk::BlendFactor::eOneMinusSrcAlpha};
    }
};

struct GraphicsPipelineDesc {
    vk::Format out_attachment_format;
    PipelineBlendDesc blending{};
    bool enable_depth_testing;
    std::vector<ShaderDesc> shaders;
    std::vector<vk::PushConstantRange> push_constant_ranges{};
    std::vector<ImageCapability> image_capabilities{};
};

} // namespace effect::renderer::vulkan

#endif
