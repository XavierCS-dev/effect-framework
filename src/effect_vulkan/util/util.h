#ifndef EFFECT_VULKAN_UTIL_H
#define EFFECT_VULKAN_UTIL_H

#include <vulkan/vulkan.hpp>

namespace effect::api::vulkan {
void check_result(vk::Result result, std::string src, bool fatal);
}

#endif
