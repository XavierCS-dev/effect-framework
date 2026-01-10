#ifndef EFFECT_VULKAN_INSTANCE_BUILDER_IMPL_H
#define EFFECT_VULKAN_INSTANCE_BUILDER_IMPL_H

#include "effect_renderer/renderer/instance.hpp"
#include <effect_renderer/renderer/instance_builder.hpp>

namespace effect::renderer {

class InstanceBuilder::Impl {
  public:
    SETTER(std::string, app_name, name)
    SETTER(bool, debug_enable, enable)

    Instance::Impl build();

    std::string app_name{};
    bool debug_enable{};
};

} // namespace effect::renderer

#endif
