#ifndef EFFECT_VULKAN_RENDER_DATA_HPP
#define EFFECT_VULKAN_RENDER_DATA_HPP

#include "effect_common/gen_vec/gen_vec.hpp"
#include "effect_renderer/common.hpp"
#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/image/image.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include "vulkan/vulkan.hpp"
#include <algorithm>

namespace effect::renderer::vulkan {

struct ResourceID {
    common::GenIndex index{};
};

struct GPUResources {
    common::GenVec<Pipeline> pipelines{};
    common::GenVec<Image> images{};
    common::GenVec<UnmanagedBuffer> buffers{};
    common::GenVec<vk::Sampler> samplers{};
    common::GenVec<DescriptorSet> descriptor_sets{};

    std::optional<Pipeline&> get(const PipelineHandle& handle) {
        return pipelines.get(handle.idx);
    }
    std::optional<Image&> get(const ImageHandle& handle) {
        return images.get(handle.idx);
    }
    std::optional<UnmanagedBuffer&> get(const BufferHandle& handle) {
        return buffers.get(handle.idx);
    }
    std::optional<vk::Sampler&> get(const SamplerHandle& handle) {
        return samplers.get(handle.idx);
    }
    std::optional<DescriptorSet&> get(DescriptorSetHandle& handle) {
        return descriptor_sets.get(handle.idx);
    }

    PipelineHandle insert(effect::renderer::vulkan::Pipeline pipeline) {
        return {pipelines.insert(std::move(pipeline))};
    }
    ImageHandle insert(effect::renderer::vulkan::Image image) {
        return {images.insert(std::move(image))};
    }

    BufferHandle insert(effect::renderer::vulkan::UnmanagedBuffer buffer) {
        return {buffers.insert(std::move(buffer))};
    }
    SamplerHandle insert(vk::Sampler sampler) {
        return {samplers.insert(std::move(sampler))};
    }
    DescriptorSetHandle insert(effect::renderer::vulkan::DescriptorSet set) {
        return {descriptor_sets.insert(std::move(set))};
    }

    void destroy(const Device& device);
};

} // namespace effect::renderer::vulkan

#endif
