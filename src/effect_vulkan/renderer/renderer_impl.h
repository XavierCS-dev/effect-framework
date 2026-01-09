#ifndef EFFECT_VULKAN_RENDERER_IMPL_H
#define EFFECT_VULKAN_RENDERER_IMPL_H

#include "effect_renderer/renderer/instance.hpp"
#include "effect_vulkan/descriptors/descriptor_pool.h"
#include "effect_vulkan/descriptors/descriptor_set.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/frame/frame.h"
#include "effect_vulkan/image/depth_image.h"
#include "effect_vulkan/instance/instance_impl.h"
#include "effect_vulkan/pipeline/pipeline.h"
#include "effect_vulkan/queue/queue.h"
#include "effect_vulkan/scene/scene_data.h"
#include "effect_vulkan/swapchain/swapchain.h"
#include "effect_vulkan/transfer/data_writer.h"
#include <cstdint>
#include <effect_renderer/renderer/renderer.hpp>
#include <effect_renderer/util/util_macros.hpp>
#include <memory>
#include <vector>
#include <vulkan/vulkan_core.h>

namespace effect::api::vulkan {

struct FrameIndices {
    uint64_t frame_index;
    uint64_t flight_index;
};
} // namespace effect::api::vulkan

namespace effect::renderer {
class Renderer::Impl {
  public:
    GETTER_REF_MUT(scene_data)
    GETTER_REF_MUT(device)
    GETTER_REF_MUT(queue)
    GETTER_REF_MUT(data_writer)
    Impl(api::vulkan::SceneData scene_data, api::vulkan::Device device,
         api::vulkan::Queue queue, api::vulkan::Swapchain swapchain,
         api::vulkan::DepthImage depth_image,
         std::vector<api::vulkan::Frame> frames,
         api::vulkan::Pipeline post_process_pipeline,
         api::vulkan::DescriptorPool post_process_pool,
         api::vulkan::DescriptorSet post_process_set,
         api::vulkan::DataWriter data_writer,
         std::unique_ptr<renderer::Instance::Impl> instance)
        : m_scene_data{std::move(scene_data)}, m_device{std::move(device)},
          m_queue{std::move(queue)}, m_swapchain{std::move(swapchain)},
          m_depth_image{std::move(depth_image)}, m_frames{std::move(frames)},
          m_post_process_pipeline{std::move(post_process_pipeline)},
          m_post_process_pool{std::move(post_process_pool)},
          m_post_process_set{post_process_set},
          m_data_writer{std::move(data_writer)},
          m_instance{std::move(instance)} {}

    GETTER_REF_MUT(instance)
    GETTER_EMBEDDED(swapchain, surface)

    void begin_frame(uint64_t frame_index);
    void draw(std::span<RenderNode> nodes);
    // TODO: Make frame dependent:
    RenderNode load_node(RenderInstanceBlockID instance_block, MeshID mesh);
    TextureID load_texture(const CombinedImage& image, SamplerID sampler);
    SamplerID load_sampler(const CombinedSampler& sampler);
    MaterialID load_material(const CombinedMaterial& material);
    MeshID load_mesh(const CombinedMesh& mesh);
    RenderInstanceBlockID load_instances(std::span<RenderInstanceData> data,
                                         MeshID mesh);
    void update_camera(const Camera& camera);
    void update_instances(RenderInstanceBlockID block_id,
                          std::span<RenderInstanceData> data);

    void remove_texture(TextureID id);
    void remove_instance_block(RenderInstanceBlockID id);
    void remove_mesh(MeshID id);
    void remove_material(MaterialID id);
    void remove_sampler(SamplerID id);

    void regenerate_draws(std::span<RenderNode> nodes);

    void idle();

    void resize(uint32_t width, uint32_t height);

    [[nodiscard]]
    std::pair<std::unique_ptr<renderer::Instance::Impl>, vk::SurfaceKHR>
    destroy();

  private:
    api::vulkan::SceneData m_scene_data;
    api::vulkan::Device m_device;
    api::vulkan::Queue m_queue;
    api::vulkan::Swapchain m_swapchain;
    api::vulkan::DepthImage m_depth_image;
    std::vector<api::vulkan::Frame> m_frames;
    api::vulkan::Pipeline m_post_process_pipeline;
    api::vulkan::DescriptorPool m_post_process_pool;
    api::vulkan::DescriptorSet m_post_process_set;
    api::vulkan::DataWriter m_data_writer;
    std::unique_ptr<renderer::Instance::Impl> m_instance;
    api::vulkan::FrameIndices m_frame_indices{};
};
} // namespace effect::renderer

#endif
