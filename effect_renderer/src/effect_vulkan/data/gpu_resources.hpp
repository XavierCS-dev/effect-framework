#ifndef EFFECT_VULKAN_RENDER_DATA_HPP
#define EFFECT_VULKAN_RENDER_DATA_HPP

#include "effect_common/gen_vec/gen_vec.hpp"
#include "effect_renderer/common.hpp"
#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/image/image.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include "effect_vulkan/texture/sampler.hpp"
#include "vulkan/vulkan.hpp"
#include <algorithm>

namespace effect::renderer::vulkan {

struct ResourceID {
    common::GenIndex index{};
};

class GPUResources {
  public:
    explicit GPUResources(const Device& device) : m_device(device) {}

    PipelineHandle create_pipeline(const PipelineDesc& desc);
    ImageHandle create_image(const ImageDesc& desc);
    BufferHandle create_buffer(const BufferDesc& desc);
    SamplerHandle create_sampler(const SamplerDesc& desc);
    DescriptorSetHandle create_descriptor_set(const DescriptorSetDesc& desc);

    std::optional<Pipeline&> get(const PipelineHandle& handle) {
        return m_pipelines.get(handle.idx);
    }
    std::optional<Image&> get(const ImageHandle& handle) {
        return m_images.get(handle.idx);
    }
    std::optional<UnmanagedBuffer&> get(const BufferHandle& handle) {
        return m_buffers.get(handle.idx);
    }
    std::optional<vk::Sampler&> get(const SamplerHandle& handle) {
        return m_samplers.get(handle.idx);
    }
    std::optional<DescriptorSet&> get(DescriptorSetHandle& handle) {
        return m_descriptor_sets.get(handle.idx);
    }

    PipelineHandle insert(effect::renderer::vulkan::Pipeline pipeline) {
        return {m_pipelines.insert(std::move(pipeline))};
    }
    ImageHandle insert(effect::renderer::vulkan::Image image) {
        return {m_images.insert(std::move(image))};
    }

    BufferHandle insert(effect::renderer::vulkan::UnmanagedBuffer buffer) {
        return {m_buffers.insert(std::move(buffer))};
    }
    SamplerHandle insert(vk::Sampler sampler) {
        return {m_samplers.insert(std::move(sampler))};
    }
    DescriptorSetHandle insert(effect::renderer::vulkan::DescriptorSet set) {
        return {m_descriptor_sets.insert(std::move(set))};
    }

    void destroy(const Device& device);

  private:
    const Device& m_device;
    common::GenVec<Pipeline> m_pipelines{};
    common::GenVec<Image> m_images{};
    common::GenVec<UnmanagedBuffer> m_buffers{};
    common::GenVec<vk::Sampler> m_samplers{};
    common::GenVec<DescriptorSet> m_descriptor_sets{};
};

} // namespace effect::renderer::vulkan

#endif
