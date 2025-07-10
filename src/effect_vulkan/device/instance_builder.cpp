#include "effect_vulkan/device/instance_builder.h"
#include "effect_vulkan/device/instance.h"
#include <memory>
#include <print>
#include <vulkan/vulkan_core.h>

using namespace effect::api::vulkan;

Instance InstanceBuilder::build() {
    auto vkb_instance_res =
        vkb::InstanceBuilder{}
            .set_app_name(app_name.c_str())
            .request_validation_layers(debug_enable)
            .use_default_debug_messenger()
            .require_api_version(api_version.at(0), api_version.at(1),
                                 api_version.at(2))
            .add_validation_feature_enable(
                VK_VALIDATION_FEATURE_ENABLE_SYNCHRONIZATION_VALIDATION_EXT)
            .build();

    if (!vkb_instance_res.has_value()) {
        std::println("{}", vkb_instance_res.error().message());
        std::abort();
    }
    auto vkb_instance = vkb_instance_res.value();
    return api::vulkan::Instance{vkb_instance.instance,
                                 vkb_instance,
                                 vulkan_11_features,
                                 vulkan_12_features,
                                 vulkan_13_features,
                                 vulkan_14_features,
                                 api_version};
}
