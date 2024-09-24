#ifndef EFFECT_ENGINE_BUILDER_H
#define EFFECT_ENGINE_BUILDER_H

#include "engine.h"
#include "images.h"
#include "mesh.h"
#include "physical_size.h"
#include "scene_data.h"
#include <cstdint>
#include <string>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

class Engine2DBuilder {
  public:
    Engine2DBuilder &set_app_name(std::string app_name);
    Engine2DBuilder &
    set_vulkan_11_features(vk::PhysicalDeviceVulkan11Features features);
    Engine2DBuilder &
    set_vulkan_12_features(vk::PhysicalDeviceVulkan12Features features);
    Engine2DBuilder &
    set_vulkan_13_features(vk::PhysicalDeviceVulkan13Features features);
    Engine2DBuilder &set_validation_layers(bool enabled);
    Engine2DBuilder &set_window_dimensions(PhysicalSize dimensions);
    Engine2DBuilder &set_present_mode(vk::PresentModeKHR present_mode);
    Engine2DBuilder &set_render_dimensions(vk::Extent2D dimensions);
    Engine2DBuilder &set_resolution(vk::Extent2D resolution);
    Engine2D build();

    // Always at least Vulkan 1.3, so it is not an option here
    std::string app_name{"Effect Engine"};
    vk::PhysicalDeviceVulkan11Features vulkan_11_features{};
    vk::PhysicalDeviceVulkan12Features vulkan_12_features{};
    vk::PhysicalDeviceVulkan13Features vulkan_13_features{};
    bool validation_layers{true};
    PhysicalSize window_dimensions{800, 600};
    vk::PresentModeKHR present_mode{vk::PresentModeKHR::eFifo};
    vk::Extent2D render_dimensions{800, 600};

  private:
    void init_handles();
    void init_swapchain();
    void init_draw_image();
    void init_window();
    void init_frame_data();
    void init_graphics_queue();
    void init_allocator();
    void init_descriptor_allocator();
    void init_compute_pipeline(); // and layout
    void init_immediate_submit();
    void init_imgui_handler();
    void init_triangle_pipeline();
    void init_mesh_pipeline();
    void init_scene_data();

    VulkanHandles handles{};
    VulkanSwapchain swapchain{};
    Image draw_image{};
    SDL_Window *window{};
    std::array<FrameData, FRAME_BUFFERING> frame_data{};
    QueueData graphics_queue{};
    VmaAllocator allocator{};
    DescriptorAllocator descriptor_allocator{};
    vk::Pipeline compute_pipeline{};
    vk::PipelineLayout compute_pipeline_layout{};
    ImmediateSubmit immediate_submit{};
    ImGuiHandler imgui_handler{};
    Pipeline triangle_pipeline{};
    Pipeline mesh_pipeline{};
    GPUMeshBuffers mesh_buffers{};
    GPUSceneData scene_data;
    vk::DescriptorSetLayout scene_data_layout;
};

} // namespace effect

#endif
