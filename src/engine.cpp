#include "engine.h"
#include "SDL3/SDL_events.h"
#include "VkBootstrap.h"
#include "buffers.h"
#include "glm/fwd.hpp"
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_vulkan.h"
#include "physical_size.h"
#include "push_constants.h"
#include "scene_data.h"
#include "types.h"
#include "util.h"
#include "vertex.h"
#include "vk_init.h"
#include "vk_mem_alloc.h"
#include <cmath>
#include <print>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>
#include <vulkan/vulkan_to_string.hpp>

using namespace effect;

void Engine2D::run() {
    std::array<Vertex, 4> rect_vertices;

    rect_vertices[0].position = {0.5, 0.0, 0};
    rect_vertices[1].position = {0.0, 0.0, 0};
    rect_vertices[2].position = {0.0, 0.5, 0};
    rect_vertices[3].position = {0.5, 0.5, 0};

    rect_vertices[0].colour = {0, 0, 0, 1.0};
    rect_vertices[1].colour = {0.5, 0.5, 0.5, 1.0};
    rect_vertices[2].colour = {1, 0, 0, 1.0};
    rect_vertices[3].colour = {0, 1, 0, 1.0};
    std::span<Vertex> vertices = rect_vertices;

    std::array<Index, 6> rect_indices;

    rect_indices[0] = 0;
    rect_indices[1] = 1;
    rect_indices[2] = 2;

    rect_indices[3] = 0;
    rect_indices[4] = 2;
    rect_indices[5] = 3;

    std::span<Index> indices = rect_indices;

    upload_mesh(indices, vertices);

    auto quit_engine = false;
    while (!quit_engine) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EventType::SDL_EVENT_QUIT) {
                quit_engine = true;
            }
            ImGui_ImplSDL3_ProcessEvent(&event);
        }

        ImGui_ImplVulkan_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();
        ImGui::ShowDemoWindow();
        ImGui::Render();
        draw();
    }
}

void Engine2D::draw() {
    auto current_frame = get_current_frame();
    auto fence_status = handles.device.waitForFences(current_frame.render_fence,
                                                     true, 1000000000);
    get_current_frame().frame_descriptors.clear_pools(handles.device);

    util::check_error(fence_status, "Fence error");
    // find out how to error handle this
    handles.device.resetFences(current_frame.render_fence);
    auto swapchain_image_index =
        handles.device
            .acquireNextImageKHR(swapchain.swapchain, 1000000000,
                                 current_frame.swapchain_semaphore, nullptr)
            .value;
    auto command_buffer = current_frame.command_buffer;
    // find out how to error handle this
    command_buffer.reset(vk::CommandBufferResetFlags{});
    auto cmd_begin_info = vk::CommandBufferBeginInfo{}.setFlags(
        vk::CommandBufferUsageFlagBits::eOneTimeSubmit);

    command_buffer.begin(cmd_begin_info);
    util::transition_image(command_buffer, draw_image.image,
                           vk::ImageLayout::eUndefined,
                           vk::ImageLayout::eGeneral);

    draw_background(command_buffer);

    util::transition_image(command_buffer, draw_image.image,
                           vk::ImageLayout::eGeneral,
                           vk::ImageLayout::eColorAttachmentOptimal);

    draw_geometry(command_buffer);

    util::transition_image(command_buffer, draw_image.image,
                           vk::ImageLayout::eColorAttachmentOptimal,
                           vk::ImageLayout::eTransferSrcOptimal);
    util::transition_image(
        command_buffer, swapchain.images[swapchain_image_index],
        vk::ImageLayout::eUndefined, vk::ImageLayout::eTransferDstOptimal);

    auto draw_image_size =
        PhysicalSize{static_cast<uint32_t>(draw_image.extent.width),
                     static_cast<uint32_t>(draw_image.extent.height)};
    auto swapchain_image_size =
        PhysicalSize{swapchain.extent.width, swapchain.extent.height};
    util::copy_image_to_image(command_buffer, draw_image.image, draw_image_size,
                              swapchain.images[swapchain_image_index],
                              swapchain_image_size);

    util::transition_image(command_buffer,
                           swapchain.images[swapchain_image_index],
                           vk::ImageLayout::eTransferDstOptimal,
                           vk::ImageLayout::eColorAttachmentOptimal);

    DrawImGui(command_buffer, swapchain.image_views[swapchain_image_index]);

    util::transition_image(command_buffer,
                           swapchain.images[swapchain_image_index],
                           vk::ImageLayout::eColorAttachmentOptimal,
                           vk::ImageLayout::ePresentSrcKHR);

    command_buffer.end();

    auto cmd_info = init::command_buffer_submit_info(command_buffer);
    auto wait_info = init::semaphore_submit_info(
        vk::PipelineStageFlagBits2::eColorAttachmentOutput,
        current_frame.swapchain_semaphore);
    auto signal_info =
        init::semaphore_submit_info(vk::PipelineStageFlagBits2::eAllGraphics,
                                    current_frame.render_semaphore);
    auto submit = init::submit_info(&cmd_info, &signal_info, &wait_info);
    graphics_queue.queue.submit2(submit, current_frame.render_fence);
    auto present_info = vk::PresentInfoKHR{}
                            .setSwapchains(swapchain.swapchain)
                            .setWaitSemaphores(current_frame.render_semaphore)
                            .setImageIndices(swapchain_image_index);
    auto present_status = graphics_queue.queue.presentKHR(present_info);
    util::check_error(present_status, "Engine2D::Draw()");
    frame_number++;
    if (present_status == vk::Result::eSuboptimalKHR) {
        swapchain.recreate_swapchain(handles, window, allocator);
    }
}

void Engine2D::draw_background(vk::CommandBuffer command_buffer) {
    command_buffer.bindPipeline(vk::PipelineBindPoint::eCompute,
                                compute_pipeline);
    command_buffer.bindDescriptorSets(vk::PipelineBindPoint::eCompute,
                                      compute_pipeline_layout, 0, 1,
                                      &draw_image.descriptor_set, 0, nullptr);
    command_buffer.dispatch(std::ceil(draw_image.extent.width / 16.0),
                            std::ceil(draw_image.extent.height / 16.0), 1);
}

void Engine2D::draw_geometry(vk::CommandBuffer command_buffer) {
    auto colour_attachment =
        init::attachment_info(draw_image.image_view, nullptr,
                              vk::ImageLayout::eColorAttachmentOptimal);
    auto render_info = init::rendering_info(
        vk::Extent2D{draw_image.extent.width, draw_image.extent.height},
        &colour_attachment, nullptr);
    command_buffer.beginRendering(&render_info);
    command_buffer.bindPipeline(vk::PipelineBindPoint::eGraphics,
                                triangle_pipeline.pipeline);

    auto view_port = vk::Viewport{}
                         .setX(0)
                         .setY(0)
                         .setWidth(draw_image.extent.width)
                         .setHeight(draw_image.extent.height)
                         .setMinDepth(0)
                         .setMaxDepth(1);
    command_buffer.setViewport(0, view_port);
    auto scissor =
        vk::Rect2D{}
            .setOffset(vk::Offset2D{}.setX(0).setY(0))
            .setExtent({draw_image.extent.width, draw_image.extent.height});
    command_buffer.setScissor(0, scissor);
    command_buffer.draw(3, 1, 0, 0);

    // If this is made a member, the deletion queue thingy method
    // may work.
    // REMEMBER: the deletion is currently at the bottom of this function!
    auto gpu_scene_data_buffer =
        AllocatedBufferBuilder{}
            .set_memory_usage(VMA_MEMORY_USAGE_CPU_TO_GPU)
            .set_usage(vk::BufferUsageFlagBits::eUniformBuffer)
            .set_allocation_size(sizeof(GPUSceneData))
            .set_allocator(allocator)
            .build();

    // TODO: Create .destroy function for the buffer
    /*
    get_current_frame().deletion_queue.push_function(
        [=, this]() { gpu_scene_data_buffer.destroy(); });
        */

    // This is the issue I saw before, can't remember the fix, look it up
    GPUSceneData *sceneUniformData =
        (GPUSceneData *)gpu_scene_data_buffer.allocation_info.pMappedData;
    *sceneUniformData = scene_data;

    // create a descriptor set that binds that buffer and update it
    vk::DescriptorSet globalDescriptor =
        get_current_frame().frame_descriptors.allocate(
            handles.device, gpu_scene_data_descriptor_set_layout);

    DescriptorWriter writer;
    writer.write_buffer(0, gpu_scene_data_buffer.buffer, sizeof(GPUSceneData),
                        0, vk::DescriptorType::eUniformBuffer);
    writer.update_set(handles.device, globalDescriptor);

    command_buffer.bindPipeline(vk::PipelineBindPoint::eGraphics,
                                mesh_pipeline.pipeline);
    auto push_constants = GPUDrawPushConstants{};
    push_constants.world_matrix = glm::mat4{1.f};
    push_constants.vertex_buffer = mesh_buffers.vertex_buffer_address;
    command_buffer.pushConstants(mesh_pipeline.pipeline_layout,
                                 vk::ShaderStageFlagBits::eVertex, 0,
                                 sizeof(GPUDrawPushConstants), &push_constants);
    command_buffer.bindIndexBuffer(mesh_buffers.index_buffer.buffer, 0,
                                   vk::IndexType::eUint32);
    command_buffer.drawIndexed(6, 1, 0, 0, 0);

    command_buffer.endRendering();
    gpu_scene_data_buffer.destroy();
}

// CHECK THIS IS CORRECT
void Engine2D::immediate_submit_cmd(
    std::function<void(vk::CommandBuffer command_buffer)> &&function) {
    util::check_error(handles.device.resetFences(1, &immediate_submit.fence),
                      "Engine2D::immediate_submit_cmd");
    immediate_submit.command_buffer.reset();
    auto begin_info = vk::CommandBufferBeginInfo{}.setFlags(
        vk::CommandBufferUsageFlagBits::eOneTimeSubmit);
    immediate_submit.command_buffer.begin(begin_info);
    function(immediate_submit.command_buffer);
    immediate_submit.command_buffer.end();
    auto cmd_submit_info =
        init::command_buffer_submit_info(immediate_submit.command_buffer);
    auto submit_info = init::submit_info(&cmd_submit_info, nullptr, nullptr);
    graphics_queue.queue.submit2(submit_info, immediate_submit.fence);
    util::check_error(handles.device.waitForFences(1, &immediate_submit.fence,
                                                   true, 999999999),
                      "Engine2D::immediate_submit_cmd");
}

void Engine2D::DrawImGui(vk::CommandBuffer command_buffer,
                         vk::ImageView target_image_view) {
    auto colour_attachment = init::attachment_info(
        target_image_view, nullptr, vk::ImageLayout::eAttachmentOptimal);
    auto render_info =
        init::rendering_info(swapchain.extent, &colour_attachment, nullptr);
    command_buffer.beginRendering(&render_info);
    ImGui_ImplVulkan_RenderDrawData(ImGui::GetDrawData(), command_buffer);
    command_buffer.endRendering();
}

Engine2D::~Engine2D() {
    handles.device.waitIdle();

    handles.device.destroyDescriptorSetLayout(
        gpu_scene_data_descriptor_set_layout);
    mesh_buffers.index_buffer.destroy();
    mesh_buffers.vertex_buffer.destroy();
    handles.device.destroyPipeline(mesh_pipeline.pipeline);
    handles.device.destroyPipelineLayout(mesh_pipeline.pipeline_layout);

    handles.device.destroyPipeline(triangle_pipeline.pipeline);
    handles.device.destroyPipelineLayout(triangle_pipeline.pipeline_layout);

    ImGui_ImplVulkan_Shutdown();
    handles.device.destroyDescriptorPool(imgui_handler.pool, nullptr);

    handles.device.destroyFence(immediate_submit.fence);
    handles.device.destroyCommandPool(immediate_submit.command_pool);
    handles.device.destroyPipelineLayout(compute_pipeline_layout, nullptr);
    handles.device.destroyPipeline(compute_pipeline, nullptr);

    descriptor_allocator.destroy_pools(handles.device);
    handles.device.destroyDescriptorSetLayout(draw_image.descriptor_set_layout);

    draw_image.destroy(handles.device);

    vmaDestroyAllocator(allocator);

    for (auto frame : this->frame_data) {
        handles.device.destroyCommandPool(frame.command_pool);
        handles.device.destroyFence(frame.render_fence);
        handles.device.destroySemaphore(frame.render_semaphore);
        handles.device.destroySemaphore(frame.swapchain_semaphore);
        frame.frame_descriptors.destroy_pools(handles.device);
    }

    handles.device.destroySwapchainKHR(swapchain.swapchain);

    for (auto image_view : swapchain.image_views) {
        handles.device.destroyImageView(image_view);
    }

    handles.instance.destroySurfaceKHR(handles.surface);
    handles.device.destroy();
    vkb::destroy_debug_utils_messenger(handles.instance,
                                       handles.debug_messenger);
    handles.instance.destroy();
    SDL_DestroyWindow(window);
    SDL_Quit();
}

void Engine2D::upload_mesh(std::span<uint32_t> &indices,
                           std::span<Vertex> &vertices) {
    auto index_buffer_size = indices.size() * sizeof(Index);
    auto vertex_buffer_size = vertices.size() * sizeof(Vertex);
    auto staging_buffer =
        AllocatedBufferBuilder{}
            .set_allocation_size(vertex_buffer_size + index_buffer_size)
            .set_allocator(allocator)
            .set_memory_usage(VMA_MEMORY_USAGE_CPU_ONLY)
            .set_usage(vk::BufferUsageFlagBits::eTransferSrc)
            .build();
    void *data = staging_buffer.allocation_info.pMappedData;
    std::memcpy(data, vertices.data(), vertex_buffer_size);

    /*
    for (auto i = 0; i < 4; ++i) {
        for (auto j = 0; j < 12; ++j) {
            if (j >= 7 && j <= 9)
                std::print("{} ", ((float *)data)[j + (i * 12)]);
        }
        std::println("");
    }
    */

    std::memcpy((char *)data + vertex_buffer_size, indices.data(),
                index_buffer_size);

    if (vertex_buffer_size != mesh_buffers.vertex_buffer_size) {
        std::println("Vertex Buffer size mismatch");
        std::abort();
    }
    if (index_buffer_size != mesh_buffers.index_buffer_size) {
        std::println("Index Buffer size mismatch");
        std::abort();
    }

    immediate_submit_cmd([&](vk::CommandBuffer cmd) {
        auto vertex_copy =
            vk::BufferCopy{0}.setDstOffset(0).setSrcOffset(0).setSize(
                vertex_buffer_size);
        cmd.copyBuffer(staging_buffer.buffer, mesh_buffers.vertex_buffer.buffer,
                       1, &vertex_copy);
        auto index_copy = vk::BufferCopy{0}
                              .setDstOffset(0)
                              .setSrcOffset(vertex_buffer_size)
                              .setSize(index_buffer_size);
        cmd.copyBuffer(staging_buffer.buffer, mesh_buffers.index_buffer.buffer,
                       1, &index_copy);
    });

    staging_buffer.destroy(); // perhaps implement deconstructor then move
    // semantics later on...
}
