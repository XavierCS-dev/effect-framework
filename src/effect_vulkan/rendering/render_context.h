#ifndef EFFECT_VULKAN_RENDER_CONTEXT_H
#define EFFECT_VULKAN_RENDER_CONTEXT_H

#include "effect_vulkan/pipeline/push_constants.h"
#include "effect_vulkan/rendering/draw_cmd.h"
#include "effect_vulkan/scene/scene_data.h"
#include <span>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {

struct RenderContext {
    // Eventually will be a buffer so draw indexed indirect can be called!
    std::span<DrawCmd> draw_commands;
    vk::ImageView target_view;
    vk::ImageView depth_view;
    std::array<vk::DescriptorSet, 2> descriptor_sets;
    vk::Pipeline pipeline;
    vk::PipelineLayout pipeline_layout;
    // Will need a submesh buffer soon!
    VertexPushConstants buffer_addresses{};
    vk::Buffer index_buffer;
    vk::Viewport viewport;
    vk::Rect2D scissor;
    vk::Rect2D render_area;

    static RenderContext from_scene(const Device& device, const SceneData& data,
                                    std::span<DrawCmd> draw_commands,
                                    vk::Extent2D render_extent,
                                    vk::ImageView depth_view);
};

} // namespace effect::api::vulkan

#endif
