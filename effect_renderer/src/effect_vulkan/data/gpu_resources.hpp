#ifndef EFFECT_VULKAN_RENDER_DATA_HPP
#define EFFECT_VULKAN_RENDER_DATA_HPP

#include "effect_common/gen_vec/gen_vec.hpp"
#include "effect_renderer/common.hpp"
#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/image/colour_attachment.hpp"
#include "effect_vulkan/image/depth_attachment.hpp"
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
    std::optional<Sampler&> get(const SamplerHandle& handle) {
        return m_samplers.get(handle.idx);
    }
    std::optional<DescriptorSet&> get(const DescriptorSetHandle& handle) {
        return m_descriptor_sets.get(handle.idx);
    }

    std::optional<DepthAttachment&> get(const DepthAttachmentHandle& handle) {
        return m_depth_attachments.get(handle.idx);
    }

    std::optional<ColourAttachment&> get(const ColourAttachmentHandle& handle) {
        return m_colour_attachments.get(handle.idx);
    }

    void destroy_pipeline(const PipelineHandle& handle);
    void destroy_image(const ImageHandle& handle);
    void destroy_buffer(const BufferHandle& handle);
    void destroy_sampler(const SamplerHandle& handle);
    void destroy_descriptor_set(const DescriptorSetHandle& handle);
    void destroy_depth_attachment(const DepthAttachmentHandle& handle);
    void destroy_colour_attachment(const ColourAttachmentHandle& handle);

    void destroy();

  private:
    const Device& m_device;
    common::GenVec<Pipeline> m_pipelines{};
    common::GenVec<Image> m_images{};
    common::GenVec<UnmanagedBuffer> m_buffers{};
    common::GenVec<Sampler> m_samplers{};
    common::GenVec<DescriptorSet> m_descriptor_sets{};
    common::GenVec<DepthAttachment> m_depth_attachments{};
    common::GenVec<ColourAttachment> m_colour_attachments{};
};

} // namespace effect::renderer::vulkan

#endif
