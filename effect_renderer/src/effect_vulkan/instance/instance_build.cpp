#include "effect_common/debug/logger.hpp"
#include "effect_renderer/renderer/instance.hpp"

using namespace effect::renderer::vulkan;

Instance Instance::build(const InstanceDesc& desc) {
    auto instance_builder = vkb::InstanceBuilder{}
                                .set_app_name(desc.app_name.c_str())
                                .request_validation_layers(desc.debug)
                                .use_default_debug_messenger()
                                .require_api_version(1, 4);
    if (desc.debug) {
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
    return Instance{vkb_instance.instance, vkb_instance};
}
