#include "util.h"
#include "VkBootstrap.h"
#include "vk_init.h"
#include "vulkan/vulkan.hpp"
#include <cstdio>
#include <cstdlib>
#include <expected>
#include <filesystem>
#include <fstream>
#include <ios>
#include <ostream>
#include <print>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>
#include <vulkan/vulkan_to_string.hpp>

namespace effect {

namespace util {

void check_error(vk::Result result, std::string message) {
#ifndef NDEBUG
    auto vk_error = vk::to_string(result);
    if (result != vk::Result::eSuccess) {
        std::println("{}: {}", message, vk_error);
    }
#endif
}

} // namespace util

} // namespace effect
