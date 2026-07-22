#ifndef EFFECT_VULKAN_RENDER_DATA_HPP
#define EFFECT_VULKAN_RENDER_DATA_HPP

#include "effect_common/gen_vec/gen_vec.hpp"
#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/image/image.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"

namespace effect::renderer::vulkan {

struct ResourceID {
    common::GenIndex index{};
};

struct RenderData {
    common::GenVec<Pipeline> pipelines{};
    common::GenVec<Image> images{};
    common::GenVec<UnmanagedBuffer> buffers{};
    common::GenVec<vk::Sampler> samplers{};
    common::GenVec<DescriptorSet> descriptor_sets{};

    void destroy(const Device& device);
};

} // namespace effect::renderer::vulkan

#endif
