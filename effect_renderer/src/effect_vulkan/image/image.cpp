#include "effect_common/debug/logger.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/image/image.hpp"
#include "effect_vulkan/util/util.hpp"
#include "vulkan/vulkan.hpp"
#include <print>
#include <vulkan/vulkan_core.h>

using namespace effect::renderer::vulkan;

void Image::resize(const Device& device, vk::Extent3D nextent) {

    image_info.create_info.extent = {.width = nextent.width,
                                     .height = nextent.height,
                                     .depth = nextent.depth};

    VkImage nimage{};
    VmaAllocation nallocation{};

    auto image_res = vmaCreateImage(device.allocator(), &image_info.create_info,
                                    &image_info.allocation_info, &nimage,
                                    &nallocation, nullptr);
    check_result(static_cast<vk::Result>(image_res),
                 std::source_location::current(), true);
    vmaDestroyImage(device.allocator(), image, allocation);
    device.device().destroyImageView(image_view);
    image = static_cast<vk::Image>(nimage);
    allocation = nallocation;
    image_info.view_info.subresourceRange = subresource_range;
    image_info.view_info.image = image;
    image_view = device.device().createImageView(image_info.view_info);
    extent = vk::Extent2D{nextent.width, nextent.height};
}
