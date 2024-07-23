#ifndef EFFECT_ENGINE_H
#define EFFECT_ENGINE_H

#include "SDL3/SDL_video.h"
#include "descriptors.h"
#include "frame_data.h"
#include "queue_data.h"
#include "vk_mem_alloc.h"
#include "vulkan_handles.h"
#include "vulkan_swapchain.h"
#include <vulkan/vulkan_structs.hpp>

namespace effect {

constexpr unsigned int FRAME_BUFFERING = 2;

class Engine2D {
  public:
    Engine2D(VulkanHandles handles, VulkanSwapchain swapchain,
             SDL_Window *window,
             std::array<FrameData, FRAME_BUFFERING> frame_data, QueueData queue,
             VmaAllocator allocator, DescriptorAllocator descriptor_allocator,
             vk::DescriptorSet draw_image_descriptor_set,
             vk::DescriptorSetLayout draw_image_descriptor_set_layout,
             vk::Pipeline compute_pipeline,
             vk::PipelineLayout compute_pipeline_layout)
        : handles{handles}, swapchain{swapchain}, window{window},
          frame_data{frame_data}, graphics_queue{queue}, allocator{allocator},
          descriptor_allocator{descriptor_allocator},
          draw_image_descriptor_set{draw_image_descriptor_set},
          draw_image_descriptor_set_layout{draw_image_descriptor_set_layout},
          compute_pipeline{compute_pipeline},
          compute_pipeline_layout{compute_pipeline_layout} {};
    void run();
    void draw();
    ~Engine2D();

  private:
    VulkanHandles handles;
    VulkanSwapchain swapchain;
    SDL_Window *window;
    std::array<FrameData, FRAME_BUFFERING> frame_data;
    uint32_t frame_number{0};
    QueueData graphics_queue;
    VmaAllocator allocator;
    DescriptorAllocator descriptor_allocator;
    vk::DescriptorSet draw_image_descriptor_set;
    vk::DescriptorSetLayout draw_image_descriptor_set_layout;
    vk::Pipeline compute_pipeline;
    vk::PipelineLayout compute_pipeline_layout;

    FrameData &get_current_frame() {
        return frame_data[frame_number % FRAME_BUFFERING];
    };

    void draw_background(vk::CommandBuffer command_buffer);
};

} // namespace effect

#endif
