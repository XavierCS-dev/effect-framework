#ifndef EFFECT_EFFECT_INSTANCE_BUILDER_H
#define EFFECT_EFFECT_INSTANCE_BUILDER_H

#include "effect/util/util_macros.h"
#include <string>
namespace effect {

template <typename I> class InstanceBuilder {
  public:
    SETTER(std::string, app_name, name)
    SETTER(bool, debug_enable, enable)

    std::string app_name{};
    bool debug_enable{};
    I build();
};

} // namespace effect

#endif
