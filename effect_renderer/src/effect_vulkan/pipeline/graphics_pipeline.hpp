#ifndef EFFECT_VULKAN_GRAPHICS_PIPELINE_HPP
#define EFFECT_VULKAN_GRAPHICS_PIPELINE_HPP

#include "effect_vulkan/common.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include "vulkan/vulkan.hpp"
#include <filesystem>

namespace effect::renderer::vulkan {

struct GraphicsPipelineDesc {
    bool enable_alpha{};
    std::vector<DepthAttachmentSlot> depth_attachments{};
    std::vector<ColourAttachmentSlot> colour_attachments{};
    std::vector<vk::PushConstantRange> push_constant_ranges{};
    std::filesystem::path vertex_shader{};
    std::filesystem::path fragment_shader{};
};

struct GraphicsPipeline {
    Pipeline pipeline;
    DescriptorSet descriptor_set;
};
} // namespace effect::renderer::vulkan

#endif
