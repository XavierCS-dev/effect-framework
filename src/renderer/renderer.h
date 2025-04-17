#ifndef EFFECT_RENDERER_H
#define EFFECT_RENDERER_H

#include "buffer_writer.h"
#include "camera.h"
#include "command_pool.h"
#include "depth_image.h"
#include "draw_image.h"
#include "effect_debug.h"
#include "image.h"
#include "image_writer.h"
#include "mesh_buffers.h"
#include "pipeline.h"
#include "swapchain.h"
#include "vulkan_handles.h"
namespace effect {

class Renderer {
  public:
    Renderer(VulkanHandles handles, CommandPool pool, Swapchain swapchain,
             VmaAllocator allocator, DrawImage draw_image,
             effect::Pipeline pipeline, MeshBuffers toy_mesh, Camera camera,
             DepthImage depth_image, MeshBuffers toy_mesh_two)
        : m_handles{handles}, m_command_pool{pool}, m_swapchain{swapchain},
          m_allocator{allocator}, m_draw_image{draw_image},
          m_graphics_pipeline{pipeline},

          m_toy_mesh{toy_mesh}, m_camera{camera}, m_depth_image{depth_image},
          m_toy_mesh_two{toy_mesh_two} {}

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
    MeshBuffers m_toy_mesh;
    Camera m_camera;
    DepthImage m_depth_image;
    MeshBuffers m_toy_mesh_two;
};

} // namespace effect

#endif
