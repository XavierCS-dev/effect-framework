#ifndef EFFECT_VULKAN_PIPELINE_HPP
#define EFFECT_VULKAN_PIPELINE_HPP

#include "vulkan/vulkan.hpp"

namespace effect::renderer::vulkan {
struct Pipeline {
    vk::Pipeline pipeline{nullptr};
    vk::PipelineLayout layout{nullptr};
};

} // namespace effect::renderer::vulkan

#endif
