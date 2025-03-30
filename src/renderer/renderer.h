#ifndef EFFECT_RENDERER_H
#define EFFECT_RENDERER_H

#include "command_pool.h"
#include "draw_image.h"
#include "effect_debug.h"
#include "image.h"
#include "pipeline.h"
#include "swapchain.h"
#include "vulkan_handles.h"
namespace effect {

class Renderer {
  public:
    Renderer(VulkanHandles handles, CommandPool pool, Swapchain swapchain,
             VmaAllocator allocator, DrawImage draw_image,
             effect::Pipeline pipeline)
        : m_handles{handles}, m_command_pool{pool}, m_swapchain{swapchain},
          m_allocator{allocator}, m_draw_image{draw_image},
          m_graphics_pipeline{pipeline} {}

    EffectError draw();
    void destroy();

  private:
    VulkanHandles m_handles;
    CommandPool m_command_pool;
    Swapchain m_swapchain;
    VmaAllocator m_allocator;
    DrawImage m_draw_image;
    uint64_t m_frame{};
    effect::Pipeline m_graphics_pipeline;
};

} // namespace effect

#endif
