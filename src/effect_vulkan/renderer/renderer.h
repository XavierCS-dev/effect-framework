#ifndef EFFECT_VULKAN_RENDERER_H
#define EFFECT_VULKAN_RENDERER_H

#include "effect/image/image_data.h"
#include "effect/util/util_macros.h"
#include "effect_vulkan/buffers/buffer.h"
#include "effect_vulkan/descriptors/descriptor_pool.h"
#include "effect_vulkan/descriptors/descriptor_set.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/image/depth_image.h"
#include "effect_vulkan/image/draw_image.h"
#include "effect_vulkan/instance/instance.h"
#include "effect_vulkan/pipeline/pipeline.h"
#include "effect_vulkan/queue/queue.h"
#include "effect_vulkan/swapchain/swapchain.h"
#include "effect_vulkan/texture/texture_pool.h"
#include "effect_vulkan/transfer/data_writer.h"
#include "glm/ext/matrix_float4x4.hpp"

#include <cstdint>
#include <vulkan/vulkan_core.h>
const uint64_t MAX_FRAMES = 2;

#include "effect_vulkan/frame/frame.h"
namespace effect::api::vulkan {
class Renderer {
  public:
    GETTER_REF_MUT(instance)
    GETTER_EMBEDDED(swapchain, surface)

    Renderer(Instance instance, Device device, Queue queue, Swapchain swapchain,
             std::vector<Frame> frames, Pipeline draw_pipeline,
             Pipeline post_process_pipeline, DescriptorSet draw_image_set,
             DrawImage draw_image, DescriptorPool descriptor_pool,
             Buffer vertex_buffer, Buffer index_buffer, DataWriter data_writer,
             glm::mat4 projection, DepthImage depth_image,
             TexturePool texture_pool, Buffer entity_data, Buffer uniform_data,
             glm::mat4 view)
        : m_instance{std::move(instance)}, m_device{std::move(device)},
          m_queue{std::move(queue)}, m_swapchain{std::move(swapchain)},
          m_frames{std::move(frames)},
          m_draw_pipeline{std::move(draw_pipeline)},
          m_post_process_pipeline{std::move(post_process_pipeline)},
          m_draw_image_set{draw_image_set}, m_draw_image{std::move(draw_image)},
          m_descriptor_pool{std::move(descriptor_pool)},
          m_vertex_buffer{std::move(vertex_buffer)},
          m_index_buffer{std::move(index_buffer)},
          m_data_writer{std::move(data_writer)}, m_projection{projection},
          m_depth_image{std::move(depth_image)},
          m_texture_pool{std::move(texture_pool)},
          m_entity_data{std::move(entity_data)},
          m_uniform_data{std::move(uniform_data)}, m_view{view} {};

    // temporary function to test usability of vertex buffer
    void init_data(effect::ImageData grass_top, effect::ImageData grass_side,
                   effect::ImageData grass_bottom);

    void draw();
    void idle();

    void resize(uint32_t width, uint32_t height);

    [[nodiscard]]
    std::pair<Instance, vk::SurfaceKHR> destroy();

  private:
    Instance m_instance;
    Device m_device;
    Queue m_queue;
    Swapchain m_swapchain;
    std::vector<Frame> m_frames;
    Pipeline m_draw_pipeline;
    Pipeline m_post_process_pipeline;
    DescriptorSet m_draw_image_set;
    DrawImage m_draw_image;
    DescriptorPool m_descriptor_pool;
    Buffer m_vertex_buffer;
    Buffer m_index_buffer;
    DataWriter m_data_writer;
    uint64_t m_frame{0};
    glm::mat4 m_projection;
    DepthImage m_depth_image;
    TexturePool m_texture_pool;
    Buffer m_entity_data;
    Buffer m_uniform_data;
    glm::mat4 m_view;
};
} // namespace effect::api::vulkan

#endif
