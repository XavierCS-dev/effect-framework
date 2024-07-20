#include "images.h"

namespace effect {
Image &Image::set_image(vk::Image image) {
    this->image = image;
    return *this;
}
Image &Image::set_image_view(vk::ImageView image_view) {
    this->image_view = image_view;
    return *this;
}
Image &Image::set_extent(vk::Extent3D extent) {
    this->extent = extent;
    return *this;
}
Image &Image::set_format(vk::Format format) {
    this->format = format;
    return *this;
}
Image &Image::set_allocation(VmaAllocation allocation) {
    this->allocation = allocation;
    return *this;
}

} // namespace effect
