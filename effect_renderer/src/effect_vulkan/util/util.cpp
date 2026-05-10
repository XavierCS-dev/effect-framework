#include "effect_common/debug/logger.hpp"
#include "effect_vulkan/util/util.hpp"
#include "vulkan/vulkan.hpp"
#include <source_location>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_to_string.hpp>

using namespace effect::renderer::vulkan;

void effect::renderer::vulkan::check_result(vk::Result result,
                                            std::source_location source,
                                            bool fatal) {
    if (result != vk::Result::eSuccess) {
        effect::log_err(vk::to_string(result), source, fatal);
    }
}
