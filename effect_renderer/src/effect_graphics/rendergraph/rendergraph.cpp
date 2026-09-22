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
#include <format>
#include <print>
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

bool RenderGraph::declare_image(ImageID id, uint32_t reference_id) {
    return m_images
        .insert(
            {reference_id, ImageResource{.image = id, .usage = ImageUsage{}}})
        .second;
}

void RenderGraph::declare_pipeline(PipelineID id, uint32_t reference_id) {
    m_pipelines.insert({reference_id, id});
}

void RenderGraph::add_pass(GraphicsPass& pass) {
    m_passes.push_back(pass.consume());
}

void RenderGraph::add_pass(ComputePass& pass) {
    m_passes.push_back(pass.consume());
}

void RenderGraph::reset() {
    m_passes.clear();
    m_pass_states.clear();
    m_images.clear();
    m_buffers.clear();
    m_pipelines.clear();
    reset_swapchain_usage();
}

RenderGraph::PassState RenderGraph::build_pass_state(const RenderPass& pass) {
    if (!pass.pipeline) {
        effect::log_err(
            std::format("Pipeline not specified for {} pass", pass.name),
            std::source_location::current(), true);
    }
    PassState pass_state{};
    for (const auto& [id, usage] : pass.buffers) {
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
    for (const auto& [id, usage] : pass.images) {
        if (!m_images.contains(id)) {
            effect::log_err(
                std::format(
                    "{} is not a rendergraph registed colour attachment", id),
                std::source_location::current(), true);
        }

        auto& image = m_images.at(id);
        pass_state.image_barriers.push_back(
            {.image = image.image, .src = image.usage, .dst = usage});
        image.usage = usage;
    }
    if (auto swapchain_image = pass.swapchain_image) {
        pass_state.swapchain_image_barrier = SwapchainImageBarrier{
            .src = m_swapchain_image.usage, .dst = *swapchain_image};
        m_swapchain_image.usage = *swapchain_image;
    }
    pass_state.pipeline = m_pipelines.at(*pass.pipeline);
    pass_state.m_callback = pass.callback;
    return pass_state;
}

void RenderGraph::compile() {
    ZoneScopedN("RenderGraph::compile");

    m_pass_states.clear();
    reset_swapchain_usage();
    for (auto& pass : m_passes) {
        m_pass_states.emplace_back(build_pass_state(pass));
    }
    m_passes.clear();
}

void RenderGraph::execute(vk::CommandBuffer cmd,
                          vulkan::GPUResources& gpu_resources,
                          vk::Image swapchain_image,
                          vk::ImageView swapchain_image_view,
                          vk::Extent2D swapchain_extent) {
    ZoneScopedN("RenderGraph::execute");

    for (auto& pass_state : m_pass_states) {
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

        for (auto& image_barrier : pass_state.image_barriers) {
            auto image = gpu_resources.get(image_barrier.image).value();

            vulkan::insert_image_barrier_custom(
                cmd, image.image,
                {.src_usage = image_barrier.src,
                 .dst_usage = image_barrier.dst,
                 .subresource_range = image.subresource_range,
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

        RenderContext context{
            gpu_resources,
            cmd,
            swapchain_image_view,
            pipeline,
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
