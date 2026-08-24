#ifndef EFFECT_VULKAN_GRAPHICS_PIPELINE_HPP
#define EFFECT_VULKAN_GRAPHICS_PIPELINE_HPP

#include "effect_renderer/common.hpp"
#include "effect_vulkan/common.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include "vulkan/vulkan.hpp"
#include <filesystem>
#include <string_view>
#include <variant>
#include <vector>

namespace effect::renderer::vulkan {

struct GraphicsPipelineDesc {
    std::string_view name{};
    bool enable_alpha{};
    std::vector<vk::PushConstantRange> push_constant_ranges{};
    std::filesystem::path vertex_shader{};
    std::filesystem::path fragment_shader{};
};

struct GraphicsPipeline {
    Pipeline pipeline{};
};
} // namespace effect::renderer::vulkan

#endif
