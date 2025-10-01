#include "effect_vulkan/util/util.h"
#include <print>
#include <vulkan/vulkan.hpp>

using namespace effect::api::vulkan;

void effect::api::vulkan::check_result(vk::Result result, std::string caller,
                                       bool fatal) {
#ifndef NDEBUG
    if (result != vk::Result::eSuccess) {
        std::println("Effect Vulkan ({}): {}", caller, vk::to_string(result));
        if (fatal) {
            std::abort();
        }
    }
#endif
}
