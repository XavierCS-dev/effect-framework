#include "engine_builder.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_pixels.h"
#include "SDL3/SDL_surface.h"
#include "SDL3/SDL_video.h"
#include "SDL3/SDL_vulkan.h"
#include "VkBootstrap.h"
#include "engine.h"
#include "frame_data.h"
#include "queue_data.h"
#include "vulkan_handles.h"
#include "vulkan_swapchain.h"
#include <cstdlib>
#include <print>
#include <stdexcept>
#include <vulkan/vulkan_enums.hpp>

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
Engine2D Engine2DBuilder::build() {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::println(
            "Error (Engine2DBuilder::build()): Failed to initialise SDL.");
        SDL_Quit();
        throw std::runtime_error{"Failed to initialise SDL " +
                                 std::string{SDL_GetError()}};
    }

    auto window =
        SDL_CreateWindow(this->app_name.c_str(), this->window_dimensions.width,
                         this->window_dimensions.height, SDL_WINDOW_VULKAN);
    if (window == nullptr) {
        std::println(
            "Error (Engine2DBuilder::build()): Failed to initialise window.");
        SDL_Quit();
        throw std::runtime_error{"Failed to initialise window " +
                                 std::string{SDL_GetError()}};
    }
    this->vulkan_13_features.setDynamicRendering(true).setSynchronization2(
        true);
    this->vulkan_12_features.setBufferDeviceAddress(true).setDescriptorIndexing(
        true);

    auto handles = VulkanHandlesBuilder{}
                       .set_app_name(this->app_name)
                       .set_window(window)
                       .set_api_version(1, 3, 0)
                       .set_vulkan_11_features(this->vulkan_11_features)
                       .set_vulkan_12_features(this->vulkan_12_features)
                       .set_vulkan_13_features(this->vulkan_13_features)
                       .set_validation_layers(this->validation_layers)
                       .build();

    auto swapchain = VulkanSwapchainBuilder{}
                         .set_handles(handles.device, handles.physical_device,
                                      handles.surface)
                         .set_present_mode(this->present_mode)
                         .set_window_dimensions(this->window_dimensions)
                         .build();

    auto frame_data = std::array<FrameData, FRAME_BUFFERING>{};
    auto graphics_queue =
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

    auto allocator_info = VmaAllocatorCreateInfo{};
    allocator_info.physicalDevice = handles.physical_device;
    allocator_info.device = handles.device;
    allocator_info.instance = handles.instance;
    allocator_info.flags = VMA_ALLOCATOR_CREATE_BUFFER_DEVICE_ADDRESS_BIT;
    VmaAllocator allocator;
    vmaCreateAllocator(&allocator_info, &allocator);

    return Engine2D{handles,    swapchain,      window,
                    frame_data, graphics_queue, allocator};
}

} // namespace effect
