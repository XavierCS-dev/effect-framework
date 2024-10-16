#include "screen_builder.h"
#include "images.h"
#include "physical_size.h"
#include "screen.h"
#include <print>

using namespace effect;

ScreenBuilder &
ScreenBuilder::set_window_dimensions(vk::Extent2D window_dimensions) {
    this->window_dimensions = window_dimensions;
    return *this;
}

ScreenBuilder &
ScreenBuilder::set_render_dimensions(vk::Extent2D render_dimensions) {
    this->render_dimensions = render_dimensions;
    return *this;
}

ScreenBuilder &
ScreenBuilder::set_present_mode(vk::PresentModeKHR present_mode) {
    this->present_mode = present_mode;
    return *this;
}

ScreenBuilder &ScreenBuilder::set_window_name(std::string window_name) {
    this->window_name = window_name;
    return *this;
}

void ScreenBuilder::init_window() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::println(
            "Error (ScreenBuilder::build()): Failed to initialise SDL.");
        SDL_Quit();
        throw std::runtime_error{"Failed to initialise SDL " +
                                 std::string{SDL_GetError()}};
    }

    window = SDL_CreateWindow(
        this->window_name.c_str(), this->window_dimensions.width,
        this->window_dimensions.height, SDL_WINDOW_VULKAN);
    if (window == nullptr) {
        std::println(
            "Error (ScreenBuilder::build()): Failed to initialise window.");
        SDL_Quit();
        throw std::runtime_error{"Failed to initialise window " +
                                 std::string{SDL_GetError()}};
    }
}

void ScreenBuilder::init_swapchain(const VulkanHandles &handles,
                                   VmaAllocator allocator) {
    swapchain =
        VulkanSwapchainBuilder{}
            .set_handles(handles.device, handles.physical_device,
                         handles.surface, allocator)
            .set_present_mode(this->present_mode)
            .set_window_dimensions(PhysicalSize{this->window_dimensions.width,
                                                this->window_dimensions.height})
            .build();
}

void ScreenBuilder::init_draw_image(const VulkanHandles &handles,
                                    DescriptorAllocator &descriptor_allocator,
                                    VmaAllocator allocator) {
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

void ScreenBuilder::init_frame_data(const VulkanHandles &handles) {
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

Screen ScreenBuilder::build(const VulkanHandles &handles,
                            VmaAllocator allocator,
                            DescriptorAllocator &descriptor_allocator) {
    init_window();
    init_swapchain(handles, allocator);
    init_draw_image(handles, descriptor_allocator, allocator);
    init_frame_data(handles);
    return Screen(window, swapchain, frame_data, draw_image, graphics_queue);
}
