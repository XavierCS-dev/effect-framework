#include "effect_common/debug/logger.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/image/image.hpp"
#include "effect_vulkan/util/util.hpp"
#include "vulkan/vulkan.hpp"
#include <print>
#include <vulkan/vulkan_core.h>

using namespace effect::renderer::vulkan;

void Image::destroy(const Device& device) {
    if (!m_alive) {
        effect::log_err("Attempted double free of texture!",
                        std::source_location::current(), true);
    }
    m_alive = false;
    device.device().destroyImageView(m_image_view);
    vmaDestroyImage(device.allocator(), m_image, m_allocation);
}

Image& Image::operator=(Image&& other) noexcept {
    if (!other.m_alive) {
        effect::log_err("Tried to move dead image into a new one!",
                        std::source_location::current(), true);
    }
    if (m_alive) {
        effect::log_err("Tried to overwrite a living image!",
                        std::source_location::current(), true);
    }
    other.m_alive = false;
    m_name = other.m_name;
    m_image = other.m_image;
    m_image_view = other.m_image_view;
    m_allocation = other.m_allocation;
    m_extent = other.m_extent;
    m_subresource_range = other.m_subresource_range;
    m_format = other.m_format;
    m_alive = true;
    return *this;
}

void Image::resize(const Device& device, vk::Extent3D extent) {

    m_image_info.create_info.extent = {
        .width = extent.width, .height = extent.height, .depth = extent.depth};

    VkImage image{};
    VmaAllocation allocation{};

    auto image_res = vmaCreateImage(
        device.allocator(), &m_image_info.create_info,
        &m_image_info.allocation_info, &image, &allocation, nullptr);
    check_result(static_cast<vk::Result>(image_res),
                 std::source_location::current(), true);
    vmaDestroyImage(device.allocator(), m_image, m_allocation);
    device.device().destroyImageView(m_image_view);
    m_image = static_cast<vk::Image>(image);
    m_allocation = allocation;
    m_image_info.view_info.subresourceRange = m_subresource_range;
    m_image_info.view_info.image = m_image;
    m_image_view = device.device().createImageView(m_image_info.view_info);
    m_extent = vk::Extent2D{extent.width, extent.height};
}
