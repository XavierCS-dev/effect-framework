#ifndef EFFECT_VULKAN_RENDER_DATA_HPP
#define EFFECT_VULKAN_RENDER_DATA_HPP

#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/image/draw_image.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include <memory>
#include <string_view>
#include <unordered_map>
namespace effect::renderer::vulkan {

struct RenderData {
    std::unordered_map<std::string_view, Pipeline> pipelines{};
    std::unordered_map<std::string_view, Image> images{};
    std::unordered_map<std::string_view, UnmanagedBuffer> buffers{};
    // unmanaged buffer is templated...so can't store generically...
};

} // namespace effect::renderer::vulkan

#endif
