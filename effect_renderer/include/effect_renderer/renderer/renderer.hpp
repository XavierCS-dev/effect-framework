#ifndef EFFECT_RENDERER_RENDERER_HPP
#define EFFECT_RENDERER_RENDERER_HPP

#include "effect_renderer/primitives/draw_cmd.hpp"
#include "effect_renderer/primitives/uniform_data.hpp"
#include "effect_renderer/scene_data/scene_data.hpp"
#include "effect_vulkan/transfer/transfer_queue.h"
#include "vulkan/vulkan.hpp"
#include <effect_common/debug/debug_ui.hpp>
#include <effect_common/util/util_macros.hpp>
#include <effect_renderer/common.h>
#include <effect_renderer/primitives/camera.hpp>
#include <effect_renderer/primitives/model_data.hpp>
#include <effect_renderer/primitives/render_instance_data.hpp>
#include <effect_renderer/primitives/render_node.hpp>
#include <effect_renderer/renderer/instance.hpp>
#include <effect_vulkan/image/depth_image.h>
#include <effect_vulkan/swapchain/swapchain.h>
#include <functional>
#include <memory>
#include <span>

namespace effect::api::vulkan {

struct FrameIndices {
    uint64_t frame_index;
    uint64_t flight_index;
};
} // namespace effect::api::vulkan

namespace effect::renderer {

struct RendererDesc {
    uint32_t window_width{};
    uint32_t window_height{};
    vk::SurfaceKHR surface{};
    EfePresentMode present_mode{};
};

class Renderer {
  public:
    Renderer(api::vulkan::Device device, api::vulkan::Queue queue,
             api::vulkan::Swapchain swapchain,
             api::vulkan::DepthImage depth_image,
             std::vector<api::vulkan::Frame> frames,
             api::vulkan::Pipeline post_process_pipeline,
             api::vulkan::DescriptorPool post_process_pool,
             api::vulkan::DescriptorSet post_process_set,
             api::vulkan::DataWriter data_writer, Instance instance,
             renderer::SceneData scene_data,
             std::unique_ptr<api::vulkan::TransferQueue> transfer_queue)
        : m_device{std::move(device)}, m_queue{std::move(queue)},
          m_swapchain{std::move(swapchain)},
          m_depth_image{std::move(depth_image)}, m_frames{std::move(frames)},
          m_post_process_pipeline{std::move(post_process_pipeline)},
          m_post_process_pool{std::move(post_process_pool)},
          m_post_process_set{post_process_set},
          m_data_writer{std::move(data_writer)},
          m_instance{std::move(instance)}, m_scene_data(std::move(scene_data)),
          m_transfer_queue{std::move(transfer_queue)} {}

    static Renderer build(const RendererDesc& desc, Instance&& instance);

    GETTER_REF_MUT(instance)
    GETTER_EMBEDDED(swapchain, surface)

    void begin_frame(uint64_t frame_index);
    void draw(std::span<RenderNode> nodes);

    void regenerate_draws(std::span<RenderNode> nodes);
    void
    update_instances(EfeRenderInstanceBlockID block_id,
                     std::span<renderer::RenderInstanceData> instance_data);

    void update_uniforms(const renderer::UniformData& uniform_data);
    EfeSamplerID insert_sampler(const renderer::CombinedSampler& sampler);
    EfeTextureID insert_texture(const renderer::CombinedImage& image,
                                EfeSamplerID sampler);
    EfeMaterialID insert_material(const renderer::CombinedMaterial& material);
    EfeMeshID insert_mesh(const renderer::CombinedMesh& mesh);
    EfeRenderInstanceBlockID
    insert_intances(std::span<renderer::RenderInstanceData> instance_data,
                    EfeMeshID mesh);

    DebugUI create_debug_ui(SDL_Window* window);
    void destroy_debug_ui(DebugUI ui);
    void set_debug_ui(const DebugUI& ui);
    void export_buffer_data(std::span<renderer::RenderNode> render_nodes,
                            DebugInfo& debug_info);
    void remove_instances(EfeRenderInstanceBlockID id);

    void idle();

    // Waits until the device is idle then resizes. It is critical that this
    // resize does not occur between passes
    void resize(uint32_t width, uint32_t height);

    [[nodiscard]]
    std::pair<renderer::Instance, vk::SurfaceKHR> destroy();

  private:
    api::vulkan::Device m_device;
    api::vulkan::Queue m_queue;
    api::vulkan::Swapchain m_swapchain;
    api::vulkan::DepthImage m_depth_image;
    std::vector<api::vulkan::Frame> m_frames;
    api::vulkan::Pipeline m_post_process_pipeline;
    api::vulkan::DescriptorPool m_post_process_pool;
    api::vulkan::DescriptorSet m_post_process_set;
    api::vulkan::DataWriter m_data_writer;
    Instance m_instance;
    renderer::SceneData m_scene_data;
    std::unique_ptr<api::vulkan::TransferQueue> m_transfer_queue;
    api::vulkan::FrameIndices m_frame_indices{};
    std::optional<const std::reference_wrapper<const DebugUI>> m_debug_ui{};
};

} // namespace effect::renderer

#endif
