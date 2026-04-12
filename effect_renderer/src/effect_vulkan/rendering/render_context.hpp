#ifndef EFFECT_VULKAN_RENDER_CONTEXT_HPP
#define EFFECT_VULKAN_RENDER_CONTEXT_HPP

#include "effect_renderer/scene_data/scene_data.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/frame/frame.hpp"
#include "effect_vulkan/pipeline/push_constants.hpp"
#include <memory>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::renderer::vulkan {

struct RenderContext {
    vk::ImageView target_view;
    vk::ImageView depth_view;
    std::array<vk::DescriptorSet, 1> descriptor_sets;
    vk::Pipeline pipeline;
    vk::PipelineLayout pipeline_layout;
    // Will need a submesh buffer soon!
    VertexPushConstants buffer_addresses{};
    vk::Buffer index_buffer;
    vk::Viewport viewport;
    vk::Rect2D scissor;
    vk::Rect2D render_area;

    static RenderContext from_scene(const Device& device,
                                    renderer::SceneData& data, Frame& frame,
                                    vk::Extent2D render_extent,
                                    vk::ImageView depth_view);
};

} // namespace effect::renderer::vulkan

#endif
