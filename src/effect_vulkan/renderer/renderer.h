#ifndef EFFECT_VULKAN_RENDERER_H
#define EFFECT_VULKAN_RENDERER_H

#include "effect/common.h"
#include "effect/gltf/gltf_loader.h"
#include "effect/image/image_data.h"
#include "effect/primitives/camera.h"
#include "effect/primitives/model_data.h"
#include "effect/primitives/render_instance_data.h"
#include "effect/util/util_macros.h"
#include "effect_vulkan/buffers/buffer.h"
#include "effect_vulkan/data/load_data.h"
#include "effect_vulkan/descriptors/descriptor_pool.h"
#include "effect_vulkan/descriptors/descriptor_set.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/image/depth_image.h"
#include "effect_vulkan/image/draw_image.h"
#include "effect_vulkan/image/image.h"
#include "effect_vulkan/instance/instance.h"
#include "effect_vulkan/pipeline/pipeline.h"
#include "effect_vulkan/queue/queue.h"
#include "effect_vulkan/scene/scene_data.h"
#include "effect_vulkan/scene/scene_renderer.h"
#include "effect_vulkan/swapchain/swapchain.h"
#include "effect_vulkan/texture/texture_pool.h"
#include "effect_vulkan/transfer/data_writer.h"
#include "glm/ext/matrix_float4x4.hpp"

#include <cstdint>
#include <vector>
#include <vulkan/vulkan_core.h>
const uint64_t MAX_FRAMES = 2;

#include "effect_vulkan/frame/frame.h"
namespace effect::api::vulkan {
class Renderer {
  public:
    Renderer(SceneData scene_data, Device device, Queue queue,
             Swapchain swapchain, DepthImage depth_image,
             std::vector<Frame> frames, Pipeline post_process_pipeline,
             DescriptorPool post_process_pool, DescriptorSet post_process_set,
             glm::mat4 projection, glm::mat4 view, DataWriter data_writer,
             Instance instance)
        : m_scene_data{std::move(scene_data)}, m_device{std::move(device)},
          m_queue{std::move(queue)}, m_swapchain{std::move(swapchain)},
          m_depth_image{std::move(depth_image)}, m_frames{std::move(frames)},
          m_post_process_pipeline{std::move(post_process_pipeline)},
          m_post_process_pool{std::move(post_process_pool)},
          m_post_process_set{post_process_set}, m_projection{projection},
          m_view{view}, m_data_writer{std::move(data_writer)},
          m_instance{std::move(instance)} {}

    GETTER_REF_MUT(instance)
    GETTER_EMBEDDED(swapchain, surface)

    void draw();
    // TODO: Make frame dependent:
    void load_node(GLTFAssetLoader& loader, uint32_t node_idx);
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
    uint64_t m_frame{0};
    [[maybe_unused]]
    glm::mat4 m_projection;
    [[maybe_unused]]
    glm::mat4 m_view;
    DataWriter m_data_writer;
    Instance m_instance;
    std::vector<RenderNode> m_loaded_nodes{};
};
} // namespace effect::api::vulkan

#endif
