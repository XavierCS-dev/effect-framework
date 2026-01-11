#ifndef EFFECT_RENDERER_INSTANCE_BUILDER_HPP
#define EFFECT_RENDERER_INSTANCE_BUILDER_HPP

#include "effect_renderer/renderer/instance.hpp"
#include "effect_renderer/util/util_macros.hpp"
#include <memory>
#include <string>
namespace effect::renderer {

class InstanceBuilder {
  public:
    SETTER(std::string, app_name, name)
    SETTER(bool, debug_enable, enable)

    Instance build();

    std::string app_name{};
    bool debug_enable{};
};

} // namespace effect::renderer

#endif
