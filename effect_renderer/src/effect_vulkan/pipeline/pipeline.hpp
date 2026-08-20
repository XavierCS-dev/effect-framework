#ifndef EFFECT_VULKAN_PIPELINE_HPP
#define EFFECT_VULKAN_PIPELINE_HPP

#include "effect_common/util/util_macros.hpp"
#include "effect_renderer/common.hpp"
#include "effect_vulkan/common.hpp"
#include "vulkan/vulkan.hpp"
#include <utility>
#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::renderer::vulkan {

class GPUResources;
class Device;

struct DepthAttachmentSlot {
    uint32_t slot{};
    DepthAttachmentID id{};
    GraphicsShaderStage stage{};
};

struct ColourAttachmentSlot {
    uint32_t slot{};
    DepthAttachmentID id{};
    GraphicsShaderStage shader_stage{};
};

struct PipelineDesc {
    vk::Format out_attachment_format;
    bool enable_alpha;
    vk::BlendFactor src_colour_factor;
    vk::BlendFactor dst_colour_factor;
    bool enable_depth_testing;
    std::vector<ShaderStage> shaders;
    std::vector<vk::DescriptorSetLayout> layouts;
    std::vector<vk::PushConstantRange> push_constant_ranges{};
};

struct Pipeline {
    vk::Pipeline pipeline{nullptr};
    vk::PipelineLayout layout{nullptr};
};

} // namespace effect::renderer::vulkan

#endif
