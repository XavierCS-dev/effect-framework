#include "engine.h"
#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_video.h"
#include "VkBootstrap.h"
#include "physical_size.h"
#include "util.h"
#include "vk_init.h"
#include "vk_mem_alloc.h"
#include <cmath>
#include <print>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

void Engine2D::run() {
    auto quit_engine = false;
    while (!quit_engine) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EventType::SDL_EVENT_QUIT) {
                quit_engine = true;
            }
        }
        draw();
    }
}

void Engine2D::draw() {
    auto current_frame = get_current_frame();
    auto fence_status = handles.device.waitForFences(current_frame.render_fence,
                                                     true, 1000000000);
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
    util::transition_image(command_buffer, swapchain.draw_image.image,
                           vk::ImageLayout::eUndefined,
                           vk::ImageLayout::eGeneral);

    draw_background(command_buffer);

    util::transition_image(command_buffer, swapchain.draw_image.image,
                           vk::ImageLayout::eGeneral,
                           vk::ImageLayout::eTransferSrcOptimal);
    util::transition_image(
        command_buffer, swapchain.images[swapchain_image_index],
        vk::ImageLayout::eUndefined, vk::ImageLayout::eTransferDstOptimal);

    auto draw_image_size = PhysicalSize{swapchain.draw_image.extent.width,
                                        swapchain.draw_image.extent.height};
    auto swapchain_image_size =
        PhysicalSize{swapchain.extent.width, swapchain.extent.height};
    util::copy_image_to_image(
        command_buffer, swapchain.draw_image.image, draw_image_size,
        swapchain.images[swapchain_image_index], swapchain_image_size);

    util::transition_image(
        command_buffer, swapchain.images[swapchain_image_index],
        vk::ImageLayout::eTransferDstOptimal, vk::ImageLayout::ePresentSrcKHR);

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
    util::check_error(present_status, "Present error");
    frame_number++;
}

void Engine2D::draw_background(vk::CommandBuffer command_buffer) {
    command_buffer.bindPipeline(vk::PipelineBindPoint::eCompute,
                                compute_pipeline);
    command_buffer.bindDescriptorSets(vk::PipelineBindPoint::eCompute,
                                      compute_pipeline_layout, 0, 1,
                                      &draw_image_descriptor_set, 0, nullptr);
    command_buffer.dispatch(
        std::ceil(swapchain.draw_image.extent.width / 16.0),
        std::ceil(swapchain.draw_image.extent.height / 16.0), 1);
}

Engine2D::~Engine2D() {
    handles.device.waitIdle();

    handles.device.destroyPipelineLayout(compute_pipeline_layout, nullptr);
    handles.device.destroyPipeline(compute_pipeline, nullptr);

    descriptor_allocator.destroy_pool(handles.device);
    handles.device.destroyDescriptorSetLayout(draw_image_descriptor_set_layout);

    handles.device.destroyImageView(swapchain.draw_image.image_view, nullptr);
    vmaDestroyImage(allocator, swapchain.draw_image.image,
                    swapchain.draw_image.allocation);

    vmaDestroyAllocator(allocator);

    for (auto frame : this->frame_data) {
        handles.device.destroyCommandPool(frame.command_pool);
        handles.device.destroyFence(frame.render_fence);
        handles.device.destroySemaphore(frame.render_semaphore);
        handles.device.destroySemaphore(frame.swapchain_semaphore);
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

} // namespace effect
