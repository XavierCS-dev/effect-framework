#include "effect/debug/logger.h"
#include "effect_vulkan/instance/instance.h"
#include "effect_vulkan/instance/instance_builder.h"
#include <vulkan/vulkan_core.h>

using namespace effect::api::vulkan;

Instance InstanceBuilder::build() {
    auto instance_builder = vkb::InstanceBuilder{}
                                .set_app_name(app_name.c_str())
                                .request_validation_layers(debug_enable)
                                .use_default_debug_messenger()
                                .require_api_version(1, 4);
    if (debug_enable) {
        instance_builder = instance_builder.add_validation_feature_enable(
            VK_VALIDATION_FEATURE_ENABLE_SYNCHRONIZATION_VALIDATION_EXT);
    }

    auto vkb_instance_res = instance_builder.build();

    if (!vkb_instance_res.has_value()) {
        effect::log_err(std::format("Failed to create instance: {}",
                                    vkb_instance_res.error().message()),
                        std::source_location::current(), true);
    }
    auto vkb_instance = vkb_instance_res.value();
    return api::vulkan::Instance{vkb_instance.instance, vkb_instance};
}
