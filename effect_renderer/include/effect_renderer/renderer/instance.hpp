#ifndef EFFECT_RENDERER_INSTANCE_HPP
#define EFFECT_RENDERER_INSTANCE_HPP

#include <effect_renderer/util/util_macros.hpp>
#include <memory>
#include <vulkan/vulkan.hpp>

namespace effect::renderer {

class Renderer;
class RendererBuilder;

class InstanceBuilder;

class Instance {
  public:
    vk::Instance instance();
    void destroy();

    Instance(const Instance&) = delete;
    Instance(Instance&&);
    Instance& operator=(Instance&&) = delete;
    Instance& operator=(const Instance&&) = delete;

    ~Instance();

  private:
    class Impl;
    friend Renderer;
    friend InstanceBuilder;
    friend RendererBuilder;
    Instance(std::unique_ptr<Instance::Impl> impl);
    std::unique_ptr<Impl> m_impl;
};
} // namespace effect::renderer

#endif
