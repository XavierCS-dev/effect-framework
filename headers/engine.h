#ifndef EFFECT_ENGINE_H
#define EFFECT_ENGINE_H

#include "SDL3/SDL_video.h"
#include "descriptors.h"
#include "frame_data.h"
#include "images.h"
#include "imgui_handler.h"
#include "immediate_submit.h"
#include "mesh.h"
#include "pipeline.h"
#include "queue_data.h"
#include "scene_data.h"
#include "vertex.h"
#include "vk_mem_alloc.h"
#include "vulkan_handles.h"
#include "vulkan_swapchain.h"
#include <functional>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

constexpr unsigned int FRAME_BUFFERING = 2;

class Engine2D {
  public:
    Engine2D(VulkanHandles handles, VulkanSwapchain swapchain,
             SDL_Window *window,
             std::array<FrameData, FRAME_BUFFERING> frame_data, QueueData queue,
             VmaAllocator allocator, DescriptorAllocator descriptor_allocator,
             vk::Pipeline compute_pipeline,
             vk::PipelineLayout compute_pipeline_layout,
             ImmediateSubmit immediate_submit, ImGuiHandler imgui_handler,
             Pipeline triangle_pipeline, GPUMeshBuffers mesh_buffers,
             Pipeline mesh_pipeline, effect::Image draw_image,
             GPUSceneData scene_data,
             vk::DescriptorSetLayout gpu_scene_data_descriptor_set_layout)
        : handles{handles}, swapchain{swapchain}, window{window},
          frame_data{frame_data}, graphics_queue{queue}, allocator{allocator},
          descriptor_allocator{descriptor_allocator},
          compute_pipeline{compute_pipeline},
          compute_pipeline_layout{compute_pipeline_layout},
          immediate_submit{immediate_submit}, imgui_handler{imgui_handler},
          triangle_pipeline{triangle_pipeline}, mesh_buffers{mesh_buffers},
          mesh_pipeline{mesh_pipeline}, draw_image{draw_image},
          scene_data{scene_data}, gpu_scene_data_descriptor_set_layout{
                                      gpu_scene_data_descriptor_set_layout} {};
    void run();
    void draw();

    void upload_mesh(std::span<uint32_t> &indices, std::span<Vertex> &vertices);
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
    effect::Image draw_image;
    vk::Pipeline compute_pipeline;
    vk::PipelineLayout compute_pipeline_layout;
    ImmediateSubmit immediate_submit;
    ImGuiHandler imgui_handler{};
    Pipeline triangle_pipeline;
    GPUMeshBuffers mesh_buffers;
    Pipeline mesh_pipeline;
    GPUSceneData scene_data;
    vk::DescriptorSetLayout gpu_scene_data_descriptor_set_layout;

    FrameData &get_current_frame() {
        return frame_data[frame_number % FRAME_BUFFERING];
    };

    void draw_background(vk::CommandBuffer command_buffer);
    void draw_geometry(vk::CommandBuffer command_buffer);

    void immediate_submit_cmd(
        std::function<void(vk::CommandBuffer command_buffer)> &&function);

    void DrawImGui(vk::CommandBuffer command_buffer,
                   vk::ImageView target_image_view);
};

} // namespace effect

#endif
