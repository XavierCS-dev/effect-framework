#ifndef EFFECT_UTIL_UTIL_H
#define EFFECT_UTIL_UTIL_H
#include "physical_size.h"
#include "vulkan/vulkan.hpp"
#include <expected>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect {
namespace util {

void transition_image(vk::CommandBuffer command_buffer, vk::Image image,
                      vk::ImageLayout old_layout, vk::ImageLayout new_layout);

void copy_image_to_image(vk::CommandBuffer command_buffer, vk::Image src,
                         PhysicalSize src_size, vk::Image dst,
                         PhysicalSize dst_size);

void check_error(vk::Result result, std::string message);

void loader_shader_module(std::string file_path, vk::Device device,
                          vk::ShaderModule *out);

} // namespace util
} // namespace effect

#endif
