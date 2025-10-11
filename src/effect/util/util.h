#ifndef EFFECT_EFFECT_UTIL_H
#define EFFECT_EFFECT_UTIL_H

#include <cstdint>
#include <string>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::util {
std::vector<uint32_t> as_bytes(std::string file_path);
}

#endif
