#ifndef EFFECT_VULKAN_RENDERER_H
#define EFFECT_VULKAN_RENDERER_H

#include "effect/util/util_macros.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/image/draw_image.h"
#include "effect_vulkan/instance/instance.h"
#include "effect_vulkan/pipeline/pipeline.h"
#include "effect_vulkan/queue/queue.h"
#include "effect_vulkan/swapchain/swapchain.h"
#include <cstdint>
const uint64_t MAX_FRAMES = 2;

#include "effect_vulkan/frame/frame.h"
namespace effect::api::vulkan {
class Renderer {
  public:
    GETTER_REF_MUT(instance)
    GETTER_EMBEDDED(swapchain, surface)

    Renderer(Instance instance, Device device, Queue queue, Swapchain swapchain,
             std::vector<Frame> frames, Pipeline pipeline, DrawImage draw_image)
        : m_instance{instance}, m_device{device}, m_queue{queue},
          m_swapchain{swapchain}, m_frames{frames}, m_pipeline{pipeline},
          m_draw_image{draw_image} {};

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
    Pipeline m_pipeline;
    DrawImage m_draw_image;
    uint64_t m_frame{0};
};
} // namespace effect::api::vulkan

#endif
