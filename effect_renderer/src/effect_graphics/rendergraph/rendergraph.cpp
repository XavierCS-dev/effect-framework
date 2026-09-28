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

RenderGraph::RenderGraph(const vulkan::Device& device,
                         vulkan::GPUResources& gpu_resources)
    : m_device{device}, m_resources{gpu_resources} {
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

bool RenderGraph::declare_image(ImageID id, uint32_t reference_id,
                                vulkan::ImageScaling scaling) {
    if (scaling.mode == vulkan::ImageScalingMode::eSwapchain) {
        m_swapchain_scaled_images.push_back(
            vulkan::ScaledImage{.image = id,
                                .scale_factor = scaling.scale_factor,
                                .reference_id = reference_id});
    }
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
    m_swapchain_scaled_images.clear();
    reset_swapchain_usage();
}

void RenderGraph::begin_frame() {
    for (auto& operation : m_deffered_ops) {
        operation();
    }
    m_deffered_ops.clear();
}

void RenderGraph::update_swapchain_scaled_images(uint32_t width,
                                                 uint32_t height) {
    for (auto& scaled_image : m_swapchain_scaled_images) {
        uint32_t swidth = static_cast<float>(width) * scaled_image.scale_factor;
        uint32_t sheight =
            static_cast<float>(height) * scaled_image.scale_factor;
        m_resources.resize_image(scaled_image.image, {swidth, sheight, 1});
        m_deffered_ops.push_back([this, image = scaled_image.reference_id]() {
            m_images.at(image).usage.layout = vk::ImageLayout::eUndefined;
        });
    }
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

void RenderGraph::execute(vk::CommandBuffer cmd, vk::Image swapchain_image,
                          vk::ImageView swapchain_image_view,
                          vk::Extent2D swapchain_extent) {
    ZoneScopedN("RenderGraph::execute");

    for (auto& pass_state : m_pass_states) {
        [[maybe_unused]] auto [_, _] =
            std::tuple<vk::CommandBuffer, vulkan::GPUResources&>{cmd,
                                                                 m_resources};
        for (auto& buffer_barrier : pass_state.buffer_barriers) {
            auto buffer = m_resources.get(buffer_barrier.buffer).value();
            vulkan::insert_buffer_barrier_custom(
                cmd, buffer.buffer,
                {.src_usage = buffer_barrier.src,
                 .dst_usage = buffer_barrier.dst});
        }

        for (auto& image_barrier : pass_state.image_barriers) {
            auto& image = m_resources.get(image_barrier.image).value();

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

        auto pipeline = m_resources.get(pass_state.pipeline).value();

        RenderContext context{m_resources, cmd, swapchain_image_view, pipeline,
                              swapchain_extent};
        pass_state.m_callback(context);
    }
}
