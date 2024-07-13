#ifndef EFFECT_UTIL_H
#define EFFECT_UTIL_H
#include "vulkan/vulkan.hpp"
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect {
namespace util {

void transition_image(vk::CommandBuffer command_buffer, vk::Image image,
                      vk::ImageLayout old_layout, vk::ImageLayout new_layout);

void check_error(vk::Result result, std::string message);

} // namespace util
} // namespace effect

#endif
