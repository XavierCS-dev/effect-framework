#include "effect_renderer/renderer/instance.hpp"
#include "effect_renderer/scene_data/scene_data.hpp"
#include "effect_vulkan/constants.h"
#include "effect_vulkan/renderer/renderer_impl.h"
#include "effect_vulkan/rendering/render_context.h"
#include "effect_vulkan/scene/scene_data_builder.h"
#include "effect_vulkan/scene/scene_renderer.h"
#include "effect_vulkan/synchronisation/barriers.h"
#include <effect_renderer/renderer/renderer.hpp>
#include <memory>
#include <utility>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::renderer;

void Renderer::Impl::idle() { m_device.device().waitIdle(); }

void Renderer::Impl::resize(uint32_t width, uint32_t height) {
    m_swapchain.resize_swapchain(m_device, vk::Extent2D{width, height});
}

std::pair<std::unique_ptr<Instance::Impl>, vk::SurfaceKHR>
Renderer::Impl::destroy() {
    m_queue.destroy(m_device);
    m_depth_image.destroy(m_device);
    m_data_writer.destroy(m_device);
    m_post_process_pipeline.destroy(m_device);
    for (auto& frame : m_frames) {
        frame.destroy(m_device);
    }
    auto surface = m_swapchain.surface();
    m_swapchain.destroy(m_device);
    m_post_process_pool.destroy(m_device);
    m_post_process_set.destroy(m_device);
    m_device.destroy();
    return {std::move(m_instance), surface};
}

void Renderer::Impl::begin_frame(uint64_t frame_index,
                                 std::unique_ptr<SceneData::Impl>& scene_data) {
    m_frame_indices = {.frame_index = frame_index,
                       .flight_index =
                           frame_index % api::vulkan::FRAMES_IN_FLIGHT};
    auto& current_frame = m_frames.at(m_frame_indices.flight_index);
    current_frame.wait_and_reset(m_device);
    scene_data->flush_transfers(m_device, m_queue, m_data_writer,
                                m_frame_indices.flight_index);
}

void Renderer::Impl::regenerate_draws(
    std::span<RenderNode> nodes, std::unique_ptr<SceneData::Impl>& scene_data) {
    for (auto& node : nodes) {
        node.draws.clear();
#ifndef NDEBUG
        assert(scene_data->meshes().contains(node.mesh));
        assert(scene_data->instances().contains(node.instance_block));
        auto& mesh_data = scene_data->meshes().get(node.mesh).value().get();
        auto& render_instance =
            scene_data->instances().get(node.instance_block).value().get();
#else
        auto& mesh_data = (*data.meshes.get(mesh)).get();
        auto& render_instance = (*data.instances.get(instance_block)).get();
#endif
        for (auto& surface : mesh_data.surfaces) {
#ifndef NDEBUG
            assert(scene_data->materials().contains(surface.material));
            auto& material =
                scene_data->materials().get(surface.material).value().get();
#else
            auto& material = (*data.materials.get(surface.material)).get();
#endif
#ifndef NDEBUG
            assert(scene_data->textures().contains_texture(material.texture));
            assert(scene_data->textures().contains_sampler(material.sampler));
#endif
            node.draws.emplace_back(
                surface.index_count, render_instance.count,
                surface.index_offset, surface.vertex_offset,
                render_instance.first_instance,
                FragmentPushConstants{
                    static_cast<uint32_t>(material.texture.index),
                    static_cast<uint32_t>(material.sampler.index)});
        }
    }
}

void Renderer::Impl::draw(std::span<RenderNode> render_nodes,
                          std::unique_ptr<SceneData::Impl>& scene_data) {
    auto frame_num = m_frame_indices.flight_index;
    auto& current_frame = m_frames.at(frame_num);
    m_swapchain.next_image(m_device, current_frame, frame_num);

    auto cmd = current_frame.command_buffer();
    auto begin_info = vk::CommandBufferBeginInfo{};
    cmd.begin(begin_info);
    api::vulkan::insert_image_barrier(
        cmd, api::vulkan::BarrierType::eDrawImageUndefinedToDraw,
        scene_data->target_image().image(),
        scene_data->target_image().subresource_range());
    api::vulkan::insert_image_barrier(
        cmd, api::vulkan::BarrierType::eDepthImageUndefinedToDraw,
        m_depth_image.image(), m_depth_image.subresource_range());
    api::vulkan::insert_image_barrier(
        cmd, api::vulkan::BarrierType::eSwapchainUndefinedToDraw,
        current_frame.swapchain_image);
    auto render_ctx = api::vulkan::RenderContext::from_scene(
        m_device, scene_data, scene_data->target_image().extent(),
        m_depth_image.image_view(), frame_num);

    auto scene_renderer = api::vulkan::SceneRenderer{render_ctx, cmd};
    scene_renderer.begin();
    for (const auto& node : render_nodes) {
        scene_renderer.draw(node.draws);
    }
    scene_renderer.end();

    api::vulkan::insert_image_barrier(
        cmd, api::vulkan::BarrierType::eDrawImageDrawToLocalRead,
        scene_data->target_image().image(),
        scene_data->target_image().subresource_range(),
        vk::DependencyFlagBits::eByRegion);

    // ====================================================================
    auto rendering_attachment_info =
        vk::RenderingAttachmentInfo{}
            .setImageView(current_frame.swapchain_image_view)
            .setImageLayout(vk::ImageLayout::eColorAttachmentOptimal)
            .setLoadOp(vk::AttachmentLoadOp::eDontCare)
            .setStoreOp(vk::AttachmentStoreOp::eStore);
    auto rendering_info =
        vk::RenderingInfo{}
            .setRenderArea(vk::Rect2D{vk::Offset2D{0, 0}, m_swapchain.extent()})
            .setLayerCount(1)
            .setColorAttachments(rendering_attachment_info);

    cmd.beginRendering(rendering_info);

    cmd.bindPipeline(vk::PipelineBindPoint::eGraphics,
                     m_post_process_pipeline.pipeline());
    cmd.bindDescriptorSets(vk::PipelineBindPoint::eGraphics,
                           m_post_process_pipeline.layout(), 0,
                           m_post_process_set.set, {});
    cmd.setViewport(
        0, vk::Viewport{}
               .setX(0)
               .setY(m_swapchain.extent().height)
               .setMinDepth(0.0)
               .setMaxDepth(1.0)
               .setWidth(m_swapchain.extent().width)
               .setHeight(-static_cast<int32_t>(m_swapchain.extent().height)));
    cmd.setScissor(0, vk::Rect2D{vk::Offset2D{0, 0}, m_swapchain.extent()});

    cmd.draw(3, 1, 0, 0);
    cmd.endRendering();

    api::vulkan::insert_image_barrier(
        cmd, api::vulkan::BarrierType::eSwapchainDrawToPresent,
        current_frame.swapchain_image);
    cmd.end();
    m_queue.submit(current_frame);
    m_swapchain.present(m_queue, m_device);
}

SceneData::Impl Renderer::Impl::allocate_scene_data(uint32_t target_width,
                                                    uint32_t target_height) {
    auto scene_data = api::vulkan::SceneDataBuilder{}
                          .set_target_format(vk::Format::eR8G8B8A8Srgb)
                          .set_target_extent({target_width, target_height})
                          .build(m_device);
    m_post_process_pool.write_image_descriptor_set(
        m_device, m_post_process_set, vk::ImageLayout::eRenderingLocalRead,
        vk::DescriptorType::eInputAttachment,
        scene_data.target_image().image_view(),
        scene_data.target_image().sampler());
    return scene_data;
}

void Renderer::Impl::destroy_scene_data(std::unique_ptr<SceneData::Impl> data) {
    data->destroy(m_device);
}

void Renderer::begin_frame(uint64_t frame_index, SceneData& scene_data) {
    m_impl->begin_frame(frame_index, scene_data.m_impl);
}
void Renderer::draw(std::span<RenderNode> nodes, SceneData& scene_data) {
    m_impl->draw(nodes, scene_data.m_impl);
}

void Renderer::regenerate_draws(std::span<RenderNode> nodes,
                                SceneData& scene_data) {
    m_impl->regenerate_draws(nodes, scene_data.m_impl);
}

void Renderer::idle() { m_impl->idle(); }

void Renderer::resize(uint32_t width, uint32_t height) {
    m_impl->resize(width, height);
}

[[nodiscard]]
std::pair<effect::renderer::Instance, vk::SurfaceKHR> Renderer::destroy() {
    auto [instance, surface] = m_impl->destroy();
    auto effect_instace = Instance{std::move(instance)};
    return {std::move(effect_instace), surface};
}

SceneData Renderer::allocate_scene_data(uint32_t target_width,
                                        uint32_t target_height) {
    return std::make_unique<SceneData::Impl>(
        m_impl->allocate_scene_data(target_width, target_height));
}

void Renderer::destroy_scene_data(SceneData data) {
    m_impl->destroy_scene_data(std::move(data.m_impl));
}

Renderer::Renderer(std::unique_ptr<Renderer::Impl> impl)
    : m_impl{std::move(impl)} {}

Renderer::Renderer(Renderer&&) = default;
Renderer::~Renderer() = default;
