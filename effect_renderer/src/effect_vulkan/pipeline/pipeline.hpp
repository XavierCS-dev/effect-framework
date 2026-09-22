#ifndef EFFECT_VULKAN_PIPELINE_HPP
#define EFFECT_VULKAN_PIPELINE_HPP

#include "effect_renderer/common.hpp"
#include "vulkan/vulkan.hpp"

namespace effect::renderer::vulkan {
struct Pipeline {
    vk::Pipeline pipeline{nullptr};
    vk::PipelineLayout layout{nullptr};
    std::vector<ImageCapability> image_capabilities{};
};

} // namespace effect::renderer::vulkan

#endif
