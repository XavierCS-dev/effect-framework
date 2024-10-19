#ifndef EFFECT_ENGINE_H
#define EFFECT_ENGINE_H

#include "SDL3/SDL_video.h"
#include "descriptors.h"
#include "frame_data.h"
#include "images.h"
#include "imgui_handler.h"
#include "immediate_submit.h"
#include "mesh.h"
#include "mesh_loader.h"
#include "pipeline.h"
#include "scene_data.h"
#include "screen.h"
#include "vertex.h"
#include "vk_mem_alloc.h"
#include "vulkan_handles.h"
#include <functional>
#include <memory>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

class Engine2D {
  public:
    Engine2D(VulkanHandles handles, VmaAllocator allocator,
             effect::Screen screen, DescriptorAllocator descriptor_allocator,
             ImmediateSubmit immediate_submit, ImGuiHandler imgui_handler,
             GPUMeshBuffers mesh_buffers, Pipeline mesh_pipeline,
             GPUSceneData scene_data,
             vk::DescriptorSetLayout gpu_scene_data_descriptor_set_layout,
             std::vector<std::shared_ptr<MeshAsset>> test_meshes)
        : handles{handles}, allocator{allocator}, screen{screen},
          descriptor_allocator{descriptor_allocator},
          immediate_submit{immediate_submit}, imgui_handler{imgui_handler},
          mesh_buffers{mesh_buffers}, mesh_pipeline{mesh_pipeline},
          scene_data{scene_data},
          gpu_scene_data_descriptor_set_layout{
              gpu_scene_data_descriptor_set_layout},
          test_meshes{test_meshes} {};
    void run();
    void draw();

    void upload_mesh(std::span<uint32_t> &indices, std::span<Vertex> &vertices);
    ~Engine2D();

  private:
    VulkanHandles handles;
    VmaAllocator allocator;
    DescriptorAllocator descriptor_allocator;
    ImmediateSubmit immediate_submit;
    ImGuiHandler imgui_handler{};
    GPUMeshBuffers mesh_buffers;
    Pipeline mesh_pipeline;
    GPUSceneData scene_data;
    effect::Screen screen;
    vk::DescriptorSetLayout gpu_scene_data_descriptor_set_layout;
    std::vector<std::shared_ptr<MeshAsset>> test_meshes;

    void draw_geometry(vk::CommandBuffer command_buffer);

    void immediate_submit_cmd(
        std::function<void(vk::CommandBuffer command_buffer)> &&function);

    void DrawImGui(vk::CommandBuffer command_buffer,
                   vk::ImageView target_image_view);
};

} // namespace effect

#endif
