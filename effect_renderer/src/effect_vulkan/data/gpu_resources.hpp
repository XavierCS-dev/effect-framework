#ifndef EFFECT_VULKAN_RENDER_DATA_HPP
#define EFFECT_VULKAN_RENDER_DATA_HPP

#include "effect_common/gen_vec/gen_vec.hpp"
#include "effect_renderer/common.hpp"
#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/common.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/image/colour_attachment.hpp"
#include "effect_vulkan/image/depth_attachment.hpp"
#include "effect_vulkan/image/image.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include "effect_vulkan/swapchain/swapchain.hpp"
#include "effect_vulkan/texture/sampler.hpp"
#include "vulkan/vulkan.hpp"
#include <algorithm>

namespace effect::renderer::vulkan {

struct ResourceID {
    common::GenIndex index{};
};

class GPUResources {
  public:
    GPUResources(const Device& device, SwapchainInfo swapchain_info,
                 ViewportInfo viewport_info)
        : m_device(device), m_swapchain_info{swapchain_info},
          m_viewport_info{viewport_info} {}

    PipelineHandle create_pipeline(const PipelineDesc& desc);
    ImageHandle create_image(const ImageDesc& desc);
    BufferHandle create_buffer(const BufferDesc& desc);
    SamplerHandle create_sampler(const SamplerDesc& desc);
    DescriptorSetHandle create_descriptor_set(const DescriptorSetDesc& desc);
    ColourAttachmentHandle
    create_colour_attachment(const ColourAttachmentDesc& desc);
    DepthAttachmentHandle
    create_depth_attachment(const DepthAttachmentDesc& desc);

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

    /// It is the responsibility of the caller to ensure no resources are in
    /// use!
    void set_swapchain_info(const SwapchainInfo& info);
    /// It is the responsibility of the caller to ensure no resources are in
    /// use!
    void set_viewport_info(const ViewportInfo& info);

    void destroy();

  private:
    Pipeline build_pipeline(const PipelineDesc& desc);
    Image build_image(const ImageDesc& desc);
    UnmanagedBuffer build_buffer(const BufferDesc& desc);
    Sampler build_sampler(const SamplerDesc& desc);
    DescriptorSet build_descriptor_set(const DescriptorSetDesc& desc);
    ColourAttachment build_colour_attachment(const ColourAttachmentDesc& desc);
    DepthAttachment build_depth_attachment(const DepthAttachmentDesc& desc);

    void free_pipeline(Pipeline& pipeline);
    void free_image(Image& image);
    void free_buffer(UnmanagedBuffer& buffer);
    void free_sampler(Sampler& sampler);
    void free_descriptor_set(DescriptorSet& set);
    void free_depth_attachment(DepthAttachment& attachment);
    void free_colour_attachment(ColourAttachment& attachment);

    vk::Extent3D get_extent(vk::Extent3D extent, AttachmentScaling scaling_mode,
                            float scale);

    const Device& m_device;
    SwapchainInfo m_swapchain_info{};
    ViewportInfo m_viewport_info{};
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
