#include "images.h"
#include "util.h"
#include "vk_init.h"
#include <print>
#include <vulkan/vulkan_handles.hpp>

namespace effect {

ImageBuilder &ImageBuilder::set_handles(VmaAllocator allocator,
                                        vk::Device device) {
    this->allocator = allocator;
    this->device = device;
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

effect::Image ImageBuilder::build() {
    if (this->allocator == nullptr || this->device == nullptr) {
        std::println("Error (ImageBuilder::build(): Handles uninitialised");
        std::abort();
    }
    vk::Image image{};
    VmaAllocation allocation{};
    auto image_info =
        init::image_create_info(this->format, this->extent, this->usage_flags);
    vmaCreateImage(this->allocator,
                   reinterpret_cast<VkImageCreateInfo *>(&image_info),
                   &this->allocation_info, reinterpret_cast<VkImage *>(&image),
                   &allocation, nullptr);
    vk::ImageView view{};
    auto view_info =
        init::imageview_create_info(this->format, image, this->aspect_flags);
    auto res = device.createImageView(&view_info, nullptr, &view);
    util::check_error(res, "ImageBuilder::Build()");
    return Image{.image = image,
                 .image_view = view,
                 .extent = extent,
                 .format = format,
                 .allocation = allocation};
}

} // namespace effect
