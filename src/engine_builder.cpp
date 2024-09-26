#include "engine_builder.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_video.h"
#include "VkBootstrap.h"
#include "descriptors.h"
#include "engine.h"
#include "frame_data.h"
#include "immediate_submit.h"
#include "mesh.h"
#include "pipeline.h"
#include "push_constants.h"
#include "queue_data.h"
#include "scene_data.h"
#include "types.h"
#include "util.h"
#include "vk_init.h"
#include "vulkan_handles.h"
#include "vulkan_swapchain.h"
#include <cstdlib>
#include <print>
#include <stdexcept>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_funcs.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

Engine2DBuilder &Engine2DBuilder::set_app_name(std::string app_name) {
    this->app_name = app_name;
    return *this;
}
Engine2DBuilder &Engine2DBuilder::set_vulkan_11_features(
    vk::PhysicalDeviceVulkan11Features features) {
    this->vulkan_11_features = features;
    return *this;
}
Engine2DBuilder &Engine2DBuilder::set_vulkan_12_features(
    vk::PhysicalDeviceVulkan12Features features) {
    this->vulkan_12_features = features;
    return *this;
}
Engine2DBuilder &Engine2DBuilder::set_vulkan_13_features(
    vk::PhysicalDeviceVulkan13Features features) {
    this->vulkan_13_features = features;
    return *this;
}
Engine2DBuilder &Engine2DBuilder::set_validation_layers(bool enabled) {
    this->validation_layers = enabled;
    return *this;
}
Engine2DBuilder &
Engine2DBuilder::set_window_dimensions(PhysicalSize dimensions) {
    this->window_dimensions = dimensions;
    return *this;
}
Engine2DBuilder &
Engine2DBuilder::set_present_mode(vk::PresentModeKHR present_mode) {
    this->present_mode = present_mode;
    return *this;
}

Engine2DBuilder &
Engine2DBuilder::set_render_dimensions(vk::Extent2D render_dimensions) {
    this->render_dimensions = render_dimensions;
    return *this;
}

// sets window size and render dimensions
Engine2DBuilder &Engine2DBuilder::set_resolution(vk::Extent2D resolution) {
    this->render_dimensions = resolution;
    this->window_dimensions = {resolution.width, resolution.height};
    return *this;
}

void Engine2DBuilder::init_window() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::println(
            "Error (Engine2DBuilder::build()): Failed to initialise SDL.");
        SDL_Quit();
        throw std::runtime_error{"Failed to initialise SDL " +
                                 std::string{SDL_GetError()}};
    }

    window =
        SDL_CreateWindow(this->app_name.c_str(), this->window_dimensions.width,
                         this->window_dimensions.height, SDL_WINDOW_VULKAN);
    if (window == nullptr) {
        std::println(
            "Error (Engine2DBuilder::build()): Failed to initialise window.");
        SDL_Quit();
        throw std::runtime_error{"Failed to initialise window " +
                                 std::string{SDL_GetError()}};
    }
}

void Engine2DBuilder::init_handles() {
    vulkan_13_features.setDynamicRendering(true).setSynchronization2(true);
    vulkan_12_features.setBufferDeviceAddress(true).setDescriptorIndexing(true);

    handles = VulkanHandlesBuilder{}
                  .set_app_name(this->app_name)
                  .set_window(window)
                  .set_api_version(1, 3, 0)
                  .set_vulkan_11_features(this->vulkan_11_features)
                  .set_vulkan_12_features(this->vulkan_12_features)
                  .set_vulkan_13_features(this->vulkan_13_features)
                  .set_validation_layers(this->validation_layers)
                  .build();
}

void Engine2DBuilder::init_allocator() {
    auto allocator_info = VmaAllocatorCreateInfo{};
    allocator_info.physicalDevice = handles.physical_device;
    allocator_info.device = handles.device;
    allocator_info.instance = handles.instance;
    allocator_info.flags = VMA_ALLOCATOR_CREATE_BUFFER_DEVICE_ADDRESS_BIT;
    vmaCreateAllocator(&allocator_info, &this->allocator);
}

void Engine2DBuilder::init_swapchain() {
    swapchain = VulkanSwapchainBuilder{}
                    .set_handles(handles.device, handles.physical_device,
                                 handles.surface, allocator)
                    .set_present_mode(this->present_mode)
                    .set_window_dimensions(this->window_dimensions)
                    .build();
}

void Engine2DBuilder::init_frame_data() {
    frame_data = std::array<FrameData, FRAME_BUFFERING>{};
    graphics_queue =
        init::get_queue_data(handles.vkb_device, vkb::QueueType::graphics);
    for (auto i = 0; i < FRAME_BUFFERING; ++i) {
        frame_data[i] =
            FrameDataBuilder{}
                .set_command_pool_flags(
                    vk::CommandPoolCreateFlagBits::eResetCommandBuffer)
                .set_queue_family_index(graphics_queue.queue_family)
                .set_device(handles.device)
                .set_buffer_count(1)
                .build();
    }
}

void Engine2DBuilder::init_descriptor_allocator() {
    std::vector<PoolSizeRatio> sizes = {{vk::DescriptorType::eStorageImage, 1}};
    descriptor_allocator = DescriptorAllocatorBuilder{}
                               .set_pool_ratios(sizes)
                               .set_handles(handles.device)
                               .set_set_count(10)
                               .build();
}

void Engine2DBuilder::init_draw_image() {
    draw_image =
        ImageBuilder{}
            .set_extent(vk::Extent3D{}
                            .setWidth(render_dimensions.width)
                            .setHeight(render_dimensions.height)
                            .setDepth(1.0))
            .set_handles(allocator, handles.device, &descriptor_allocator)
            .set_shader_stages(vk::ShaderStageFlagBits::eCompute)
            .build();

    auto image_info = vk::DescriptorImageInfo{}
                          .setImageLayout(vk::ImageLayout::eGeneral)
                          .setImageView(draw_image.image_view);
    auto draw_image_write =
        vk::WriteDescriptorSet{}
            .setDstBinding(0)
            .setDstSet(draw_image.descriptor_set)
            .setDescriptorCount(1)
            .setDescriptorType(vk::DescriptorType::eStorageImage)
            .setImageInfo(image_info);
    handles.device.updateDescriptorSets(1, &draw_image_write, 0, nullptr);
}

void Engine2DBuilder::init_compute_pipeline() {
    auto compute_layout = vk::PipelineLayoutCreateInfo{}
                              .setSetLayouts(draw_image.descriptor_set_layout)
                              .setSetLayoutCount(1);

    util::check_error(handles.device.createPipelineLayout(
                          &compute_layout, nullptr, &compute_pipeline_layout),
                      "Engine2DBuilder::init_compute_pipeline");

    vk::ShaderModule compute_draw_shader{};
    util::loader_shader_module("../shaders/compute.spv", handles.device,
                               &compute_draw_shader);
    auto stage_info = vk::PipelineShaderStageCreateInfo{}
                          .setStage(vk::ShaderStageFlagBits::eCompute)
                          .setModule(compute_draw_shader)
                          .setPName("main");
    auto compute_pipeline_create_info = vk::ComputePipelineCreateInfo{}
                                            .setLayout(compute_pipeline_layout)
                                            .setStage(stage_info);
    compute_pipeline =
        handles.device
            .createComputePipeline(VK_NULL_HANDLE, compute_pipeline_create_info)
            .value;
    handles.device.destroyShaderModule(compute_draw_shader, nullptr);
}

void Engine2DBuilder::init_immediate_submit() {
    auto command_pool_info = init::command_pool_create_info(
        graphics_queue.queue_family,
        vk::CommandPoolCreateFlagBits::eResetCommandBuffer);
    util::check_error(
        handles.device.createCommandPool(&command_pool_info, nullptr,
                                         &immediate_submit.command_pool),
        "Engine2DBuilder::init_immediate_submit");
    auto allocate_info =
        init::command_buffer_allocate_info(immediate_submit.command_pool, 1);
    util::check_error(handles.device.allocateCommandBuffers(
                          &allocate_info, &immediate_submit.command_buffer),
                      "Engine2DBuilder::init_immediate_submit");
    auto fence_create_info =
        vk::FenceCreateInfo{}.setFlags(vk::FenceCreateFlagBits::eSignaled);
    util::check_error(handles.device.createFence(&fence_create_info, nullptr,
                                                 &immediate_submit.fence),
                      "Engine2DBuilder::init_immediate_submit");
}

void Engine2DBuilder::init_imgui_handler() {
    imgui_handler =
        ImGuiHandler::init(handles, swapchain, graphics_queue, window);
}

void Engine2DBuilder::init_triangle_pipeline() {
    vk::ShaderModule triangle_frag;
    util::loader_shader_module("../shaders/triangle_frag.spv", handles.device,
                               &triangle_frag);
    vk::ShaderModule triangle_vert;
    util::loader_shader_module("../shaders/triangle_vert.spv", handles.device,
                               &triangle_vert);

    auto pipeline_layout_info = vk::PipelineLayoutCreateInfo{};
    vk::PipelineLayout triangle_pipeline_layout{};
    auto pipeline_layout_res = handles.device.createPipelineLayout(
        &pipeline_layout_info, nullptr, &triangle_pipeline_layout);
    util::check_error(pipeline_layout_res, "Engine2DBuilder::Build()");
    triangle_pipeline =
        PipelineBuilder{}
            .set_pipeline_layout(triangle_pipeline_layout)
            .add_shader_stage(vk::ShaderStageFlagBits::eVertex, triangle_vert)
            .add_shader_stage(vk::ShaderStageFlagBits::eFragment, triangle_frag)
            .set_input_topology(vk::PrimitiveTopology::eTriangleList)
            .set_polygon_mode(vk::PolygonMode::eFill)
            .set_cull_mode(vk::CullModeFlagBits::eBack)
            .set_front_face(vk::FrontFace::eCounterClockwise)
            .set_enable_multisampling(false)
            .set_enable_blending(false)
            .set_enable_colour_blending(false)
            .set_enable_depth_testing(false)
            .set_colour_attachment_format(draw_image.format)
            .set_depth_format(vk::Format::eUndefined)
            .set_device(handles.device)
            .build();
    handles.device.destroyShaderModule(triangle_vert, nullptr);
    handles.device.destroyShaderModule(triangle_frag, nullptr);
}

void Engine2DBuilder::init_mesh_pipeline() {

    vk::ShaderModule triangle_frag;
    util::loader_shader_module("../shaders/triangle_frag.spv", handles.device,
                               &triangle_frag);
    vk::ShaderModule triangle_vert;
    util::loader_shader_module("../shaders/ctmv.spv", handles.device,
                               &triangle_vert);
    auto buffer_range = vk::PushConstantRange{}
                            .setOffset(0)
                            .setSize(sizeof(GPUDrawPushConstants))
                            .setStageFlags(vk::ShaderStageFlagBits::eVertex);
    auto pipeline_layout_info = vk::PipelineLayoutCreateInfo{}
                                    .setPPushConstantRanges(&buffer_range)
                                    .setPushConstantRangeCount(1);
    auto pipeline_layout =
        handles.device.createPipelineLayout(pipeline_layout_info, nullptr);

    mesh_pipeline =
        PipelineBuilder{}
            .set_pipeline_layout(pipeline_layout)
            .add_shader_stage(vk::ShaderStageFlagBits::eVertex, triangle_vert)
            .add_shader_stage(vk::ShaderStageFlagBits::eFragment, triangle_frag)
            .set_input_topology(vk::PrimitiveTopology::eTriangleList)
            .set_polygon_mode(vk::PolygonMode::eFill)
            .set_cull_mode(vk::CullModeFlagBits::eBack)
            .set_front_face(vk::FrontFace::eCounterClockwise)
            .set_enable_multisampling(false)
            .set_enable_blending(true)
            .set_enable_colour_blending(false)
            .set_enable_depth_testing(false)
            .set_colour_attachment_format(draw_image.format)
            .set_depth_format(vk::Format::eUndefined)
            .set_device(handles.device)
            .build();
    handles.device.destroyShaderModule(triangle_frag);
    handles.device.destroyShaderModule(triangle_vert);
    mesh_buffers = GPUMeshBuffersBuilder{}
                       .set_allocator(allocator)
                       .set_device(handles.device)
                       .set_vertex_buffer_size(sizeof(Vertex) * 4)
                       .set_index_buffer_size(sizeof(Index) * 6)
                       .build();
}

void Engine2DBuilder::init_scene_data() {
    scene_data_layout =
        DescriptorLayoutBuilder{}
            .add_binding(0, vk::DescriptorType::eUniformBuffer)
            .set_shader_stages(vk::ShaderStageFlagBits::eVertex |
                               vk::ShaderStageFlagBits::eFragment)
            .set_handles(handles.device)
            .build();
    scene_data = GPUSceneData{};
}

Engine2D Engine2DBuilder::build() {
    init_window();
    init_handles();
    init_allocator();
    init_swapchain();
    init_frame_data();
    init_descriptor_allocator();
    init_draw_image();
    init_compute_pipeline();
    init_immediate_submit();
    init_imgui_handler();
    init_triangle_pipeline();
    init_mesh_pipeline();
    init_scene_data();

    return Engine2D{handles,
                    swapchain,
                    window,
                    frame_data,
                    graphics_queue,
                    allocator,
                    descriptor_allocator,
                    compute_pipeline,
                    compute_pipeline_layout,
                    immediate_submit,
                    imgui_handler,
                    triangle_pipeline,
                    mesh_buffers,
                    mesh_pipeline,
                    draw_image,
                    scene_data,
                    scene_data_layout};
}

} // namespace effect
