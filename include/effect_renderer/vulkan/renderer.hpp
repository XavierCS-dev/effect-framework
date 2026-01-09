#ifndef EFFECT_VULKAN_RENDERER_H
#define EFFECT_VULKAN_RENDERER_H

#include <effect_renderer/common.hpp>
#include <effect_renderer/util/util_macros.hpp>

#include <cstdint>
#include <vulkan/vulkan_core.h>
const uint64_t MAX_FRAMES = 2;

namespace effect::api::vulkan {

struct FrameIndices {
    uint64_t frame_index;
    uint64_t flight_index;
};

class Renderer {
  public:
    GETTER_REF_MUT(scene_data)
    GETTER_REF_MUT(device)
    GETTER_REF_MUT(queue)
    GETTER_REF_MUT(data_writer)
    Renderer(SceneData scene_data, Device device, Queue queue,
             Swapchain swapchain, DepthImage depth_image,
             std::vector<Frame> frames, Pipeline post_process_pipeline,
             DescriptorPool post_process_pool, DescriptorSet post_process_set,
             DataWriter data_writer, Instance instance)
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
    std::pair<Instance, vk::SurfaceKHR> destroy();

  private:
    SceneData m_scene_data;
    Device m_device;
    Queue m_queue;
    Swapchain m_swapchain;
    DepthImage m_depth_image;
    std::vector<Frame> m_frames;
    Pipeline m_post_process_pipeline;
    DescriptorPool m_post_process_pool;
    DescriptorSet m_post_process_set;
    DataWriter m_data_writer;
    Instance m_instance;
    FrameIndices m_frame_indices;
};
} // namespace effect::api::vulkan

#endif
