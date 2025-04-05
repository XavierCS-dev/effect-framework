#ifndef EFFECT_RENDERER_H
#define EFFECT_RENDERER_H

#include "buffer_writer.h"
#include "command_pool.h"
#include "draw_image.h"
#include "effect_debug.h"
#include "image.h"
#include "image_writer.h"
#include "pipeline.h"
#include "swapchain.h"
#include "vulkan_handles.h"
namespace effect {

class Renderer {
  public:
    Renderer(VulkanHandles handles, CommandPool pool, Swapchain swapchain,
             VmaAllocator allocator, DrawImage draw_image,
             effect::Pipeline pipeline, Buffer rectangle_vertices,
             Buffer rectangle_indices,
             vk::DeviceAddress rectangle_vertex_address,
             BufferWriter buffer_writer)
        : m_handles{handles}, m_command_pool{pool}, m_swapchain{swapchain},
          m_allocator{allocator}, m_draw_image{draw_image},
          m_graphics_pipeline{pipeline},
          m_rectangle_vertices{rectangle_vertices},
          m_rectangle_indices{rectangle_indices},
          m_rectangle_vertex_address{rectangle_vertex_address},
          m_buffer_writer{buffer_writer} {}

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
    Buffer m_rectangle_vertices;
    Buffer m_rectangle_indices;
    vk::DeviceAddress m_rectangle_vertex_address;
    BufferWriter m_buffer_writer;
};

} // namespace effect

#endif
