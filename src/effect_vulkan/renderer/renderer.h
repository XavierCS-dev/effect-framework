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
#include "effect_vulkan/scene/scene_data.h"
#include "effect_vulkan/scene/scene_renderer.h"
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

    void draw();
    void idle();

    void resize(uint32_t width, uint32_t height);

    [[nodiscard]]
    std::pair<Instance, vk::SurfaceKHR> destroy();

  private:
    SceneData m_scene_data;
    SceneRenderer m_scene_renderer;
    Device m_device;
    Queue m_queue;
    Swapchain m_swapchain;
    DepthImage m_depth_image;
    std::vector<Frame> m_frames;
    Pipeline m_post_process_pipeline;
    DescriptorPool m_post_process_pool;
    DescriptorSet m_post_process_set;
    uint64_t m_frame{0};
    glm::mat4 m_projection;
    glm::mat4 m_view;
    DataWriter m_data_writer;
    Instance m_instance;
};
} // namespace effect::api::vulkan

#endif
