#ifndef EFFECT_RENDERER_INSTANCE_BUILDER_HPP
#define EFFECT_RENDERER_INSTANCE_BUILDER_HPP

#include "effect_renderer/renderer/instance.hpp"
#include "effect_renderer/util/util_macros.hpp"
#include <memory>
#include <string>
namespace effect::renderer {

class InstanceBuilder {
  public:
    InstanceBuilder();

    SETTER(std::string, app_name, name)
    SETTER(bool, debug_enable, enable)

    Instance build();

    InstanceBuilder& operator=(const InstanceBuilder&) = delete;
    InstanceBuilder& operator=(InstanceBuilder&&) = delete;
    InstanceBuilder(const InstanceBuilder&) = delete;
    InstanceBuilder(InstanceBuilder&&);
    ~InstanceBuilder();

    std::string app_name{};
    bool debug_enable{};

  private:
    class Impl;
    std::unique_ptr<Impl> m_impl;
};

} // namespace effect::renderer

#endif
