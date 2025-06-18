#ifndef EFFECT_VULKAN_IMAGE_H
#define EFFECT_VULKAN_IMAGE_H

#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>

namespace effect::api::vulkan {
class Image {
  public:
    vk::Image image;
    vk::ImageView view;
    vk::ImageLayout layout;
};
} // namespace effect::api::vulkan

#endif
