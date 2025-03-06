#ifndef EFFECT_UTIL_UTIL_H
#define EFFECT_UTIL_UTIL_H
#include "vulkan/vulkan.hpp"
#include <expected>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>

#define SETTER(type, long_name, short_name)                                    \
    auto& set_##long_name(type short_name) {                                   \
        this->long_name = short_name;                                          \
        return *this;                                                          \
    }

#define SETTER_EMPLACE(type, long_name, short_name)                            \
    auto& add_##short_name(type short_name) {                                  \
        this->long_name.emplace_back(short_name);                              \
        return *this;                                                          \
    }

namespace effect {
namespace util {

void check_error(vk::Result result, std::string message);

} // namespace util
} // namespace effect

#endif
