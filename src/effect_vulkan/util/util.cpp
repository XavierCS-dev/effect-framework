#include "effect_renderer/debug/logger.hpp"
#include "effect_vulkan/common.h"
#include "effect_vulkan/util/util.h"
#include <source_location>
#include <span>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_to_string.hpp>

using namespace effect::api::vulkan;

void effect::api::vulkan::check_result(vk::Result result,
                                       std::source_location source,
                                       bool fatal) {
    if (result != vk::Result::eSuccess) {
        effect::log_err(vk::to_string(result), source, fatal);
    }
}
