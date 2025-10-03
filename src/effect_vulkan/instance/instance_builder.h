#ifndef EFFECT_VULKAN_INSTANCE_BUILDER_H
#define EFFECT_VULKAN_INSTANCE_BUILDER_H

#include "effect/util/util_macros.h"
#include "effect_vulkan/instance/instance.h"
#include <cstdint>
#include <memory>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect::api::vulkan {

class InstanceBuilder {
  public:
    SETTER(std::string, app_name, name)
    SETTER(bool, debug_enable, enable)

    api::vulkan::Instance build();

    std::string app_name{};
    bool debug_enable{};
};

} // namespace effect::api::vulkan

#endif
