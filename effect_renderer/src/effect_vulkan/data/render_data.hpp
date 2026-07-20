#ifndef EFFECT_VULKAN_RENDER_DATA_HPP
#define EFFECT_VULKAN_RENDER_DATA_HPP

#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/image/image.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include <string_view>
#include <unordered_map>
namespace effect::renderer::vulkan {

struct RenderData {
    std::unordered_map<std::string, Pipeline> pipelines{};
    std::unordered_map<std::string, Image> images{};
    std::unordered_map<std::string, UnmanagedBuffer> buffers{};
    std::unordered_map<std::string, vk::Sampler> samplers{};
    std::unordered_map<std::string, DescriptorSet> descriptor_sets{};

    void destroy(const Device& device);
};

} // namespace effect::renderer::vulkan

#endif
