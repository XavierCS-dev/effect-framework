#ifndef EFFECT_UTIL_UTIL_H
#define EFFECT_UTIL_UTIL_H
#include "vulkan/vulkan.hpp"
#include <expected>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect {
namespace util {

void check_error(vk::Result result, std::string message);

} // namespace util
} // namespace effect

#endif
