#include "effect_common/debug/logger.hpp"
#include "effect_renderer/common.hpp"
#include "effect_renderer/rendergraph/render_resource.hpp"
#include "effect_renderer/rendergraph/rendergraph.hpp"
#include "effect_renderer/rendergraph/renderpass.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/image/image.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include "effect_vulkan/synchronisation/barriers.hpp"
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

void RenderGraph::destroy() { m_device.device().waitIdle(); }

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
    m_swapchain_image = SwapchainImageResource{
        .usage = ImageUsage{
            .layout = vk::ImageLayout::eUndefined,
            .stages = vk::PipelineStageFlagBits2::eColorAttachmentOutput,
            .access = vk::AccessFlagBits2::eNone,
        }};
}

void RenderGraph::declare_graphics_pipeline(GraphicsPipelineID id,
                                            std::string_view name) {
    m_graphics_pipelines.insert({name, id});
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
        if (!m_swapchain_image) {
            effect::log_err(
                "Pass uses swapchain image that isn't declared in the graph",
                std::source_location::current(), true);
        }
        pass_state.swapchain_image_barrier = SwapchainImageBarrier{
            .src = m_swapchain_image.value().usage, .dst = *swapchain_image};
        m_swapchain_image->usage = *swapchain_image;
    }
    pass_state.pipeline = m_graphics_pipelines.at(pass.m_pipeline);
    pass_state.m_callback = pass.m_callback;
    return pass_state;
}

void RenderGraph::compile() {
    m_graphics_pass_states.clear();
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

    for (auto& pass_state : m_graphics_pass_states) {
        [[maybe_unused]] auto [_, _] =
            std::tuple<vk::CommandBuffer, vulkan::GPUResources&>{cmd,
                                                                 gpu_resources};
        for (auto& buffer_barrier : pass_state.buffer_barriers) {
            auto buffer = gpu_resources.get(buffer_barrier.buffer).value();
            auto barrier = vk::BufferMemoryBarrier2{}
                               .setBuffer(buffer.buffer)
                               .setSize(vk::WholeSize)
                               .setSrcAccessMask(buffer_barrier.src.access)
                               .setSrcStageMask(buffer_barrier.src.stages)
                               .setDstAccessMask(buffer_barrier.dst.access)
                               .setDstStageMask(buffer_barrier.dst.stages)
                               .setSrcQueueFamilyIndex(vk::QueueFamilyIgnored)
                               .setDstQueueFamilyIndex(vk::QueueFamilyIgnored);
            cmd.pipelineBarrier2(
                vk::DependencyInfo{}
                    .setDependencyFlags(vk::DependencyFlagBits::eByRegion)
                    .setBufferMemoryBarriers(barrier));
        }

        for (auto& attachment_barrier : pass_state.colour_attachment_barriers) {
            auto attachment =
                gpu_resources.get(attachment_barrier.attachment).value();
            auto barrier =
                vk::ImageMemoryBarrier2{}
                    .setImage(attachment.image.image)
                    .setOldLayout(attachment_barrier.src.layout)
                    .setNewLayout(attachment_barrier.dst.layout)
                    .setSubresourceRange(attachment.image.subresource_range)
                    .setSrcAccessMask(attachment_barrier.src.access)
                    .setSrcStageMask(attachment_barrier.src.stages)
                    .setDstAccessMask(attachment_barrier.dst.access)
                    .setDstStageMask(attachment_barrier.dst.stages)
                    .setSrcQueueFamilyIndex(vk::QueueFamilyIgnored)
                    .setDstQueueFamilyIndex(vk::QueueFamilyIgnored);
            cmd.pipelineBarrier2(
                vk::DependencyInfo{}
                    .setDependencyFlags(vk::DependencyFlagBits::eByRegion)
                    .setImageMemoryBarriers(barrier));
        }

        for (auto& attachment_barrier : pass_state.depth_attachment_barriers) {
            auto attachment =
                gpu_resources.get(attachment_barrier.attachment).value();
            auto barrier =
                vk::ImageMemoryBarrier2{}
                    .setImage(attachment.image.image)
                    .setOldLayout(attachment_barrier.src.layout)
                    .setNewLayout(attachment_barrier.dst.layout)
                    .setSubresourceRange(attachment.image.subresource_range)
                    .setSrcAccessMask(attachment_barrier.src.access)
                    .setSrcStageMask(attachment_barrier.src.stages)
                    .setDstAccessMask(attachment_barrier.dst.access)
                    .setDstStageMask(attachment_barrier.dst.stages)
                    .setSrcQueueFamilyIndex(vk::QueueFamilyIgnored)
                    .setDstQueueFamilyIndex(vk::QueueFamilyIgnored);
            cmd.pipelineBarrier2(
                vk::DependencyInfo{}
                    .setDependencyFlags(vk::DependencyFlagBits::eByRegion)
                    .setImageMemoryBarriers(barrier));
        }

        if (auto swapchain_barrier = pass_state.swapchain_image_barrier) {
            auto barrier =
                vk::ImageMemoryBarrier2{}
                    .setImage(swapchain_image)
                    .setOldLayout(swapchain_barrier->src.layout)
                    .setNewLayout(swapchain_barrier->dst.layout)
                    .setSubresourceRange(
                        vk::ImageSubresourceRange{}
                            .setAspectMask(vk::ImageAspectFlagBits::eColor)
                            .setBaseArrayLayer(0)
                            .setBaseMipLevel(0)
                            .setLayerCount(1)
                            .setLevelCount(1))
                    .setSrcAccessMask(swapchain_barrier->src.access)
                    .setSrcStageMask(swapchain_barrier->src.stages)
                    .setDstAccessMask(swapchain_barrier->dst.access)
                    .setDstStageMask(swapchain_barrier->dst.stages)
                    .setSrcQueueFamilyIndex(vk::QueueFamilyIgnored)
                    .setDstQueueFamilyIndex(vk::QueueFamilyIgnored);
            cmd.pipelineBarrier2(
                vk::DependencyInfo{}
                    .setDependencyFlags(vk::DependencyFlagBits::eByRegion)
                    .setImageMemoryBarriers(barrier));
        }

        auto pipeline = gpu_resources.get(pass_state.pipeline).value();

        RenderContext context{gpu_resources,
                              cmd,
                              swapchain_image_view,
                              pipeline.pipeline,
                              gpu_resources.get_graphics_descriptor_sets(),
                              swapchain_extent};
        pass_state.m_callback(context);
    }
}
