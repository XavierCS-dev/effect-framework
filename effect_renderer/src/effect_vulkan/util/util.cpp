#include "effect_common/debug/logger.hpp"
#include "effect_vulkan/util/util.h"
#include "vulkan/vulkan.hpp"
#include <source_location>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_to_string.hpp>

using namespace effect::api::vulkan;

void effect::api::vulkan::check_result(vk::Result result,
                                       std::source_location source,
                                       bool fatal) {
    if (result != vk::Result::eSuccess) {
        effect::log_err(vk::to_string(result), source, fatal);
    }
}

vk::Filter effect::api::vulkan::get_filter(renderer::ModelFilter filter) {
    switch (filter) {
    case effect::renderer::ModelFilter::eLinearMipMapNearest:
    case effect::renderer::ModelFilter::eLinearMipMapLinear:
    case effect::renderer::ModelFilter::eLinear:
        return vk::Filter::eLinear;
    case effect::renderer::ModelFilter::eNearestMipMapNearest:
    case effect::renderer::ModelFilter::eNearestMipMapLinear:
    case effect::renderer::ModelFilter::eNearest:
        return vk::Filter::eNearest;
    default:
        effect::log_err(std::format("Unsupport min sampler type: {}",
                                    static_cast<uint32_t>(filter)),
                        std::source_location::current(), true);
    }
    return vk::Filter::eLinear;
}

vk::SamplerMipmapMode
effect::api::vulkan::get_sampler_filter(renderer::ModelFilter filter) {
    switch (filter) {
    case effect::renderer::ModelFilter::eLinearMipMapNearest:
    case effect::renderer::ModelFilter::eLinearMipMapLinear:
    case effect::renderer::ModelFilter::eLinear:
        return vk::SamplerMipmapMode::eLinear;
    case effect::renderer::ModelFilter::eNearestMipMapNearest:
    case effect::renderer::ModelFilter::eNearestMipMapLinear:
    case effect::renderer::ModelFilter::eNearest:
        return vk::SamplerMipmapMode::eNearest;
    default:
        effect::log_err(std::format("Unsupport min sampler type: {}",
                                    static_cast<uint32_t>(filter)),
                        std::source_location::current(), true);
    }
    return vk::SamplerMipmapMode::eLinear;
}
