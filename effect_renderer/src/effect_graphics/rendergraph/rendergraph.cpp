#include "effect_common/debug/logger.hpp"
#include "effect_renderer/common.hpp"
#include "effect_renderer/rendergraph/render_resource.hpp"
#include "effect_renderer/rendergraph/rendergraph.hpp"
#include "effect_renderer/rendergraph/renderpass.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/image/image.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include "vulkan/vulkan.hpp"
#include <algorithm>
#include <format>
#include <print>
#include <stack>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

using namespace effect::renderer;

void RenderGraph::declare_buffer(BufferID id, std::string_view name) {
    m_buffers.insert(
        {name, BufferResource{.buffer = id, .state = BufferGraphState{}}});
}

void RenderGraph::declare_colour_attachment(ColourAttachmentID id,
                                            std::string_view name) {
    m_colour_attachments.insert(
        {name, ColourAttachmentResource{.attachment = id,
                                        .state = ImageGraphState{}}});
}

void RenderGraph::declare_depth_attachment(DepthAttachmentID id,
                                           std::string_view name) {
    m_depth_attachments.insert(
        {name, DepthAttachmentResource{.attachment = id,
                                       .state = ImageGraphState{}}});
}

void RenderGraph::declare_swapchain_image() {
    m_swapchain_image = SwapchainImageResource{.state = {}};
}

void RenderGraph::add_pass(const GraphicsPass& pass) {
    m_graphics_passes.push_back(pass);
}

void RenderGraph::update_buffer_state(const GraphicsPass& pass) {
    for (const auto& [name, usage] : pass.m_buffers) {
        [[maybe_unused]]
        auto& buffer_resource = m_buffers.at(name);
    }
}

void RenderGraph::compile(vulkan::GPUResources& gpu_resources) {
    auto& _ = gpu_resources;

    // TODO: how do I represent the fact that some jobs can execute out of
    // order? The only thing I can think of is just simply just submitting
    // everything and letting GPU barriers do the job
}
