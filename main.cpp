#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_video.h"
#include "SDL3/SDL_vulkan.h"
#include "command_pool_builder.h"
#include "image.h"
#include "image_builder.h"
#include "image_descriptors.h"
#include "image_writer.h"
#include "swapchain.h"
#include "swapchain_builder.h"
#include "vma.h"
#include "vulkan_handles.h"
#include <print>
#include <unistd.h>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

int main(void) {
    SDL_Init(SDL_INIT_VIDEO);
    auto window = SDL_CreateWindow("Memes", 1280, 720, SDL_WINDOW_VULKAN);
    auto features12 =
        vk::PhysicalDeviceVulkan12Features{}.setTimelineSemaphore(true);
    auto features13 =
        vk::PhysicalDeviceVulkan13Features{}.setSynchronization2(true);
    auto instance = effect::InstanceBuilder{}
                        .set_vulkan_12_features(features12)
                        .set_vulkan_13_features(features13)
                        .set_api_version({1, 3, 0})
                        .set_app_name("Test")
                        .set_validation_layers(true)
                        .build();
    vk::SurfaceKHR surface;
    SDL_Vulkan_CreateSurface(window, instance.instance, nullptr,
                             reinterpret_cast<VkSurfaceKHR*>(&surface));
    auto handles = effect::VulkanHandlesBuilder{}
                       .set_instance(instance)
                       .set_surface(surface)
                       .build();
    auto swapchain = effect::SwapchainBuilder{}
                         .set_hdr(false)
                         .set_present_mode(vk::PresentModeKHR::eMailbox)
                         .set_window_dimensions({1280, 720})
                         .build(handles);
    auto command_pool =
        effect::CommandPoolBuilder{}
            .set_queue_family_index(handles.graphics_queue.queue_family)
            .build(handles);

    auto allocator_info = VmaAllocatorCreateInfo{};
    allocator_info.device = handles.device;
    allocator_info.physicalDevice = handles.physical_device;
    allocator_info.instance = handles.instance.instance;
    /*
    allocator_info.flags = VmaAllocatorCreateFlagBits::
        VMA_ALLOCATOR_CREATE_KHR_DEDICATED_ALLOCATION_BIT;
        */
    VmaAllocator allocator;
    vmaCreateAllocator(&allocator_info, &allocator);

    std::array<uint32_t, 1> queue_family = {
        handles.graphics_queue.queue_family};
    auto draw_image =
        effect::ImageBuilder{}
            .set_access_flags(vk::AccessFlagBits2::eColorAttachmentRead |
                              vk::AccessFlagBits2::eColorAttachmentWrite)
            .set_stage_flags(vk::PipelineStageFlagBits2::eColorAttachmentOutput)
            .set_usage_flags(vk::ImageUsageFlagBits::eTransferSrc |
                             vk::ImageUsageFlagBits::eColorAttachment)
            .set_extent(vk::Extent3D{1280, 720, 1})
            .set_sample_flags(vk::SampleCountFlagBits::e1)
            .set_queue_family_indices(queue_family)
            .build(handles, allocator);
    auto transition_info =
        effect::ImageTransitionDescriptor{}
            .set_dst_access(vk::AccessFlagBits2::eColorAttachmentWrite)
            .set_dst_aspect(vk::ImageAspectFlagBits::eColor)
            .set_dst_layout(vk::ImageLayout::eAttachmentOptimal)
            .set_dst_queue_family(handles.graphics_queue.queue_family)
            .set_dst_stage(vk::PipelineStageFlagBits2::eColorAttachmentOutput)
            .set_src(draw_image);
    effect::ImageWriter::transition_image(transition_info, handles,
                                          command_pool);

    auto frame = 0;
    auto running = true;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }
        auto next_img = swapchain.next_image(handles, command_pool, frame);
        command_pool.submit(handles);
        std::array<vk::Semaphore, 1> semaphore = {command_pool.semaphore()};
        swapchain.present(handles, semaphore, next_img);
        command_pool.reset_buffers(handles);
        ++frame;
    }
    command_pool.reset_buffers(handles); // Ensure semaphores etc aren't in use
    command_pool.destroy(handles);
    SDL_DestroyWindow(window);
    swapchain.destroy(handles);
    handles.destroy();
    SDL_Quit();
    /*

    auto allocator_info = VmaAllocatorCreateInfo{};
    allocator_info.device = handles.device;
    allocator_info.physicalDevice = handles.physical_device;
    allocator_info.instance = handles.instance;
    allocator_info.vulkanApiVersion =
        vk::apiVersionMajor(1) | vk::apiVersionMinor(3);
    VmaAllocator allocator;
    vmaCreateAllocator(&allocator_info, &allocator);
    std::vector<uint32_t> indices = {handles.graphics_queue.queue_family};
    auto image = effect::ImageBuilder{}
                     .set_image_type(vk::ImageType::e2D)
                     .set_view_type(vk::ImageViewType::e2D)
                     .set_view_components(vk::ComponentMapping{}
                                              .setA(vk::ComponentSwizzle::eA)
                                              .setB(vk::ComponentSwizzle::eB)
                                              .setG(vk::ComponentSwizzle::eG)
                                              .setA(vk::ComponentSwizzle::eA))
                     .set_array_layers(1)
                     .set_base_array_layer(0)
                     .set_base_mip_level(0)
                     .set_mip_levels(1)
                     .set_format(vk::Format::eR32G32B32A32Sfloat)
                     .set_queue_family_indices(indices)
                     .set_aspect_mask(vk::ImageAspectFlagBits::eColor)
                     .set_sample_flags(vk::SampleCountFlagBits::e1)
                     .set_usage_flags(vk::ImageUsageFlagBits::eTransferSrc |
                                      vk::ImageUsageFlagBits::eTransferDst |
                                      vk::ImageUsageFlagBits::eInputAttachment)
                     .set_extent(vk::Extent3D{1280, 720, 1})
                     .build(handles.device, allocator);

    auto swapchain =
        effect::VulkanSwapchainBuilder{}
            .set_present_mode(vk::PresentModeKHR::eMailbox)
            .set_window_dimensions(vk::Extent2D{1280, 720})
            .set_surface(handles.surface)
            .build(handles.device, handles.physical_device, allocator);
    auto submission =
        effect::CommandPoolBuilder{}
            .set_queue_family_index(handles.graphics_queue.queue_family)
            .build(handles.device);
    auto pipeline_layout =
        effect::PipelineLayoutBuilder{}.build(handles.device);
    auto graphics_pipeline =
        effect::graphics::GraphicsPipelineBuilder{}
            .set_viewport_count(1)
            .set_scissor_count(1)
            .set_layout(pipeline_layout)
            .set_msaa_sample_count(vk::SampleCountFlagBits::e1)
            .add_shader_stage(
                vk::PipelineShaderStageCreateInfo{}
                    .setStage(vk::ShaderStageFlagBits::eVertex)
                    .setPName("main")
                    .setModule(effect::ShaderModuleBuilder{}
                                   .set_code_path(
                                       "/home/xavier/projects/effect-renderer/"
                                       "shaders/triangle_vert.spv")
                                   .build(handles.device)))
            .add_shader_stage(
                vk::PipelineShaderStageCreateInfo{}
                    .setStage(vk::ShaderStageFlagBits::eFragment)
                    .setPName("main")
                    .setModule(effect::ShaderModuleBuilder{}
                                   .set_code_path(
                                       "/home/xavier/projects/effect-renderer/"
                                       "shaders/triangle_frag.spv")
                                   .build(handles.device))

                    )
            .build(handles);
    while (true) {
        submission.record(
            [&](vk::CommandBuffer buffer) {
                auto swap_image = handles.device.acquireNextImageKHR(
                    swapchain.swapchain, 999999);
                sleep(1);
                return effect::EffectError::Success;
            },
            handles);
        submission.submit(handles,
    vk::PipelineStageFlagBits2::eAllGraphics);
        submission.reset_buffers(handles);
    }
    */
}
