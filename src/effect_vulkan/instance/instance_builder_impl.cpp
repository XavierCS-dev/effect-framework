#include "effect_renderer/debug/logger.hpp"
#include "effect_renderer/renderer/instance.hpp"
#include "effect_vulkan/instance/instance_builder_impl.h"
#include "effect_vulkan/instance/instance_impl.h"
#include <effect_renderer/renderer/instance_builder.hpp>
#include <memory>

using namespace effect::renderer;

Instance::Impl InstanceBuilder::Impl::build() {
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
    return Instance::Impl{vkb_instance.instance, vkb_instance};
}

Instance InstanceBuilder::build() {
    m_impl = std::make_unique<InstanceBuilder::Impl>(InstanceBuilder::Impl{});
    m_impl->set_app_name(app_name);
    m_impl->set_debug_enable(debug_enable);
    return Instance{std::make_unique<Instance::Impl>(m_impl->build())};
}

InstanceBuilder::InstanceBuilder() = default;
InstanceBuilder::InstanceBuilder(InstanceBuilder&&) = default;
InstanceBuilder::~InstanceBuilder() = default;
