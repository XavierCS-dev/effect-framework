#ifndef EFFECT_EFFECT_INSTANCE_BUILDER_H
#define EFFECT_EFFECT_INSTANCE_BUILDER_H

#include "effect/descriptors/descriptors.h"
#include "effect/device/instance.h"
#include "effect/util/util_macros.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/device/instance.h"
#include "effect_vulkan/queue/queue.h"
#include "effect_vulkan/swapchain/swapchain.h"
#include <variant>
namespace effect {

class InstanceBuilder {
  public:
    SETTER(std::string, app_name, name)
    SETTER(bool, debug_enable, enable)
    SETTER(GraphicsAPI, graphics_api, api)

    std::string app_name{};
    bool debug_enable{};
    GraphicsAPI graphics_api{};
    std::variant<Instance<api::vulkan::Instance, api::vulkan::Device,
                          api::vulkan::Swapchain, api::vulkan::Queue>>
    build();

  private:
    api::vulkan::Instance init_vulkan_instance();
};

} // namespace effect

#endif
