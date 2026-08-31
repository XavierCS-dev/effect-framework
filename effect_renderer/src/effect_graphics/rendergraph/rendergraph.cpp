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
#include <tuple>
#include <unordered_map>
#include <vector>

using namespace effect::renderer;

void RenderGraph::declare_buffer(BufferID id, std::string_view name) {
    m_buffers.insert(
        {name, BufferResource{.buffer = id, .usage = BufferUsage{}}});
}

void RenderGraph::declare_colour_attachment(ColourAttachmentID id,
                                            std::string_view name) {
    m_colour_attachments.insert(
        {name,
         ColourAttachmentResource{.attachment = id, .usage = ImageUsage{}}});
}

void RenderGraph::declare_depth_attachment(DepthAttachmentID id,
                                           std::string_view name) {
    m_depth_attachments.insert(
        {name,
         DepthAttachmentResource{.attachment = id, .usage = ImageUsage{}}});
}

void RenderGraph::declare_swapchain_image() {
    m_swapchain_image = SwapchainImageResource{.usage = ImageUsage{}};
}

void RenderGraph::declare_pipeline(PipelineID id, std::string_view name) {
    m_pipelines.insert({name, id});
}

void RenderGraph::add_pass(const GraphicsPass& pass) {
    m_graphics_passes.push_back(pass);
}

RenderGraph::GraphicsPassState
RenderGraph::build_graphics_pass_state(const GraphicsPass& pass) {
    GraphicsPassState pass_state{};
    for (const auto& [name, usage] : pass.m_buffers) {
        auto& buffer_resource = m_buffers.at(name);
        pass_state.buffer_barriers.push_back({.buffer = buffer_resource.buffer,
                                              .src = buffer_resource.usage,
                                              .dst = usage});
        buffer_resource.usage = usage;
    }
    for (const auto& [name, usage] : pass.m_colour_attachments) {
        auto& colour_attachment = m_colour_attachments.at(name);
        pass_state.colour_attachment_barriers.push_back(
            {.attachment = colour_attachment.attachment,
             .src = colour_attachment.usage,
             .dst = usage});
        colour_attachment.usage = usage;
    }
    for (const auto& [name, usage] : pass.m_depth_attachments) {
        auto& depth_attachment = m_depth_attachments.at(name);
        pass_state.depth_attachment_barriers.push_back(
            {.attachment = depth_attachment.attachment,
             .src = depth_attachment.usage,
             .dst = usage});
        depth_attachment.usage = usage;
    }
    if (auto swapchain_image = pass.m_swapchain_image) {
        pass_state.swapchain_image_barrier = SwapchainImageBarrier{
            .src = m_swapchain_image.value().usage, .dst = *swapchain_image};
    }
    pass_state.pipeline = m_pipelines.at(pass.m_pipeline);
    return pass_state;
}

void RenderGraph::compile() {
    for (auto& pass : m_graphics_passes) {
        m_graphics_pass_states.emplace_back(build_graphics_pass_state(pass));
    }
}

void RenderGraph::execute(vk::CommandBuffer cmd,
                          vulkan::GPUResources& gpu_resources) {
    for (auto& pass_state : m_graphics_pass_states) {
        [[maybe_unused]] auto [_, _] =
            std::tuple<vk::CommandBuffer, vulkan::GPUResources&>{cmd,
                                                                 gpu_resources};
        // TODO: Apply barriers
        // Bind pipeline
        // Bind descriptors
        // bind viewport and scissors.
        // Create context
        // Call user function with context
        std::println("Here!: {}", pass_state.buffer_barriers.size());
    }
}
