#include "images.h"
#include "SDL3/SDL_video.h"
#include "descriptors.h"
#include "util.h"
#include "vk_init.h"
#include <print>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect;

const vk::Extent3D MAX_EXTENT = vk::Extent3D{8192, 8192, 1};

ImageBuilder &
ImageBuilder::set_handles(VmaAllocator allocator, vk::Device device,
                          DescriptorAllocator *descriptor_allocator) {
    this->allocator = allocator;
    this->device = device;
    this->descriptor_allocator = descriptor_allocator;
    return *this;
}
ImageBuilder &ImageBuilder::set_usage_flags(vk::ImageUsageFlags flags) {
    this->usage_flags = flags;
    return *this;
}
ImageBuilder &ImageBuilder::set_allocation_info(VmaAllocationCreateInfo info) {
    this->allocation_info = info;
    return *this;
}
ImageBuilder &ImageBuilder::set_format(vk::Format format) {
    this->format = format;
    return *this;
}
ImageBuilder &ImageBuilder::set_extent(vk::Extent3D extent) {
    this->extent = extent;
    return *this;
}

ImageBuilder &ImageBuilder::set_aspect_flags(vk::ImageAspectFlags flags) {
    this->aspect_flags = flags;
    return *this;
}

ImageBuilder &
ImageBuilder::set_shader_stages(vk::ShaderStageFlagBits shader_stages) {
    this->shader_stages = shader_stages;
    return *this;
}

effect::Image ImageBuilder::build() {
    if (this->allocator == nullptr || this->device == nullptr ||
        descriptor_allocator == nullptr) {
        std::println("Error (ImageBuilder::build(): Handles uninitialised");
        std::abort();
    }
    effect::Image image{};
    image.image = vk::Image{};
    image.allocation = VmaAllocation{};
    auto image_info =
        init::image_create_info(this->format, MAX_EXTENT, this->usage_flags);
    util::check_error(
        static_cast<vk::Result>(vmaCreateImage(
            this->allocator, reinterpret_cast<VkImageCreateInfo *>(&image_info),
            &this->allocation_info, reinterpret_cast<VkImage *>(&image.image),
            &image.allocation, nullptr)),
        "ImageBuilder::build");
    image.image_view = vk::ImageView{};
    auto view_info = init::imageview_create_info(this->format, image.image,
                                                 this->aspect_flags);
    auto res = device.createImageView(&view_info, nullptr, &image.image_view);
    util::check_error(res, "ImageBuilder::Build()");
    auto descriptor_set_layout =
        DescriptorLayoutBuilder{}
            .add_binding(0, vk::DescriptorType::eStorageImage)
            .set_handles(device)
            .set_shader_stages(shader_stages)
            .build();
    auto descriptor_set =
        descriptor_allocator->allocate(device, descriptor_set_layout);

    image.extent = extent;
    image.format = format;
    image.descriptor_set = descriptor_set;
    image.descriptor_set_layout = descriptor_set_layout;
    image.allocator = allocator;
    return image;
}

// Possibly later, consider allocating large image, and just resizing true
// extent based on new size
void Image::recreate(SDL_Window *window, VmaAllocator allocator,
                     vk::Device device,
                     DescriptorAllocator *descriptor_allocator) {
    Descriptor sets must be destroyed etc.....
    so we can't just do this. Yea..try extent resizing method instead.
    In terms of recreating the swapchain, find a way to make that cleaner.
    Perhaps deleted the clone method for images
    Clone method may be useful elsewhere tho...
    (cloning builder config for quick recreation)

    this->destroy(device);
    int width;
    int height;
    SDL_GetWindowSize(window, &width, &height);
    this->builder.set_handles(allocator, device, descriptor_allocator)
        .set_extent(vk::Extent3D{(uint32_t)width, (uint32_t)height, 1});
    auto image = builder.build();
    this->builder = image.builder;
    this->image = image.image;
    this->image_view = image.image_view;
    this->allocation = image.allocation;
    this->allocator = image.allocator;
    this->descriptor_set = image.descriptor_set;
    this->descriptor_set_layout = image.descriptor_set_layout;
    this->extent = image.extent;
    this->format = image.format;
    * /
}

void Image::destroy(vk::Device device) {
    device.destroyImageView(image_view, nullptr);
    vmaDestroyImage(allocator, image, allocation);
}
