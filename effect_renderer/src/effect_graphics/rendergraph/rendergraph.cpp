#include "effect_common/debug/logger.hpp"
#include "effect_renderer/common.hpp"
#include "effect_renderer/rendergraph/render_resource.hpp"
#include "effect_renderer/rendergraph/rendergraph.hpp"
#include "effect_renderer/rendergraph/renderpass.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/image/image.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include "effect_vulkan/swapchain/swapchain.hpp"
#include "effect_vulkan/synchronisation/barriers.hpp"
#include "tracy/Tracy.hpp"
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

RenderGraph::RenderGraph(const vulkan::Device& device) : m_device{device} {
    reset_swapchain_usage();
}

void RenderGraph::reset_swapchain_usage() {
    m_swapchain_image = {
        .usage = ImageUsage{
            .layout = vk::ImageLayout::eUndefined,
            .stages = vk::PipelineStageFlagBits2::eColorAttachmentOutput,
            .access = vk::AccessFlagBits2::eNone,
        }};
}

void RenderGraph::destroy() { m_device.device().waitIdle(); }

bool RenderGraph::declare_buffer(BufferID id, uint32_t reference_id) {
    return m_buffers
        .insert({reference_id,
                 BufferResource{.buffer = id, .usage = BufferUsage{}}})
        .second;
}

void RenderGraph::declare_transient_buffer(BufferID id, uint32_t reference_id) {
    m_buffers.insert_or_assign(reference_id,
                               BufferResource{.buffer = id, .usage = {}});
}

bool RenderGraph::declare_colour_attachment(ColourAttachmentID id,
                                            uint32_t reference_id) {
    return m_colour_attachments
        .insert({reference_id, ColourAttachmentResource{.attachment = id,
                                                        .usage = ImageUsage{}}})
        .second;
}

void RenderGraph::declare_transient_colour_attachment(ColourAttachmentID id,
                                                      uint32_t reference_id) {
    m_colour_attachments.insert_or_assign(
        reference_id,
        ColourAttachmentResource{.attachment = id, .usage = ImageUsage{}});
}

bool RenderGraph::declare_depth_attachment(DepthAttachmentID id,
                                           uint32_t reference_id) {
    return m_depth_attachments
        .insert({reference_id, DepthAttachmentResource{.attachment = id,
                                                       .usage = ImageUsage{}}})
        .second;
}

void RenderGraph::declare_transient_depth_attachment(DepthAttachmentID id,
                                                     uint32_t reference_id) {
    m_depth_attachments.insert_or_assign(
        reference_id,
        DepthAttachmentResource{.attachment = id, .usage = ImageUsage{}});
}

void RenderGraph::declare_graphics_pipeline(GraphicsPipelineID id,
                                            uint32_t reference_id) {
    m_graphics_pipelines.insert({reference_id, id});
}

void RenderGraph::add_pass(const GraphicsPass& pass) {
    m_graphics_passes.push_back(pass);
}

void RenderGraph::reset() {
    m_graphics_passes.clear();
    m_graphics_pass_states.clear();
    m_colour_attachments.clear();
    m_depth_attachments.clear();
    m_graphics_pipelines.clear();
    reset_swapchain_usage();
}

RenderGraph::GraphicsPassState
RenderGraph::build_graphics_pass_state(const GraphicsPass& pass) {
    if (!pass.m_pipeline) {
        effect::log_err(
            std::format("Pipeline not specified for {} pass", pass.name()),
            std::source_location::current(), true);
    }
    GraphicsPassState pass_state{};
    for (const auto& [id, usage] : pass.m_buffers) {
        if (!m_buffers.contains(id)) {
            effect::log_err(
                std::format("{} is not a rendergraph registered buffer", id),
                std::source_location::current(), true);
        }
        auto& buffer_resource = m_buffers.at(id);
        pass_state.buffer_barriers.push_back({.buffer = buffer_resource.buffer,
                                              .src = buffer_resource.usage,
                                              .dst = usage});
        buffer_resource.usage = usage;
    }
    for (const auto& [id, usage] : pass.m_colour_attachments) {
        if (!m_colour_attachments.contains(id)) {
            effect::log_err(
                std::format(
                    "{} is not a rendergraph registed colour attachment", id),
                std::source_location::current(), true);
        }

        auto& colour_attachment = m_colour_attachments.at(id);
        pass_state.colour_attachment_barriers.push_back(
            {.attachment = colour_attachment.attachment,
             .src = colour_attachment.usage,
             .dst = usage});
        colour_attachment.usage = usage;
    }
    for (const auto& [id, usage] : pass.m_depth_attachments) {
        if (!m_depth_attachments.contains(id)) {
            effect::log_err(
                std::format("{} is not a rendergraph registed depth attachment",
                            id),
                std::source_location::current(), true);
        }

        auto& depth_attachment = m_depth_attachments.at(id);
        pass_state.depth_attachment_barriers.push_back(
            {.attachment = depth_attachment.attachment,
             .src = depth_attachment.usage,
             .dst = usage});
        depth_attachment.usage = usage;
    }
    if (auto swapchain_image = pass.m_swapchain_image) {
        pass_state.swapchain_image_barrier = SwapchainImageBarrier{
            .src = m_swapchain_image.usage, .dst = *swapchain_image};
        m_swapchain_image.usage = *swapchain_image;
    }
    pass_state.pipeline = m_graphics_pipelines.at(*pass.m_pipeline);
    pass_state.m_callback = pass.m_callback;
    return pass_state;
}

void RenderGraph::compile() {
    ZoneScopedN("RenderGraph::compile");

    m_graphics_pass_states.clear();
    reset_swapchain_usage();
    for (auto& pass : m_graphics_passes) {
        m_graphics_pass_states.emplace_back(build_graphics_pass_state(pass));
    }
    m_graphics_passes.clear();
}

void RenderGraph::execute(vk::CommandBuffer cmd,
                          vulkan::GPUResources& gpu_resources,
                          vk::Image swapchain_image,
                          vk::ImageView swapchain_image_view,
                          vk::Extent2D swapchain_extent) {
    ZoneScopedN("RenderGraph::execute");

    for (auto& pass_state : m_graphics_pass_states) {
        [[maybe_unused]] auto [_, _] =
            std::tuple<vk::CommandBuffer, vulkan::GPUResources&>{cmd,
                                                                 gpu_resources};
        for (auto& buffer_barrier : pass_state.buffer_barriers) {
            auto buffer = gpu_resources.get(buffer_barrier.buffer).value();
            vulkan::insert_buffer_barrier_custom(
                cmd, buffer.buffer,
                {.src_usage = buffer_barrier.src,
                 .dst_usage = buffer_barrier.dst});
        }

        for (auto& attachment_barrier : pass_state.colour_attachment_barriers) {
            auto attachment =
                gpu_resources.get(attachment_barrier.attachment).value();

            vulkan::insert_image_barrier_custom(
                cmd, attachment.image.image,
                {.src_usage = attachment_barrier.src,
                 .dst_usage = attachment_barrier.dst,
                 .subresource_range = attachment.image.subresource_range,
                 .dependency_flags = vk::DependencyFlagBits::eByRegion});
        }

        for (auto& attachment_barrier : pass_state.depth_attachment_barriers) {
            auto attachment =
                gpu_resources.get(attachment_barrier.attachment).value();
            vulkan::insert_image_barrier_custom(
                cmd, attachment.image.image,
                {.src_usage = attachment_barrier.src,
                 .dst_usage = attachment_barrier.dst,
                 .subresource_range = attachment.image.subresource_range,
                 .dependency_flags = vk::DependencyFlagBits::eByRegion});
        }

        if (auto swapchain_barrier = pass_state.swapchain_image_barrier) {
            vulkan::insert_image_barrier_custom(
                cmd, swapchain_image,
                {.src_usage = swapchain_barrier->src,
                 .dst_usage = swapchain_barrier->dst,
                 .subresource_range = vulkan::Swapchain::subresource_range(),
                 .dependency_flags = vk::DependencyFlagBits::eByRegion});
        }

        auto pipeline = gpu_resources.get(pass_state.pipeline).value();

        GraphicsContext context{
            gpu_resources,
            cmd,
            swapchain_image_view,
            pipeline.pipeline,
            gpu_resources.get_graphics_descriptor_sets(),
            swapchain_extent,
            vk::Viewport{}
                .setX(0)
                .setY(swapchain_extent.height)
                .setMinDepth(0.0)
                .setMaxDepth(1.0)
                .setWidth(swapchain_extent.width)
                .setHeight(-static_cast<int32_t>(swapchain_extent.height))};
        pass_state.m_callback(context);
    }
}
