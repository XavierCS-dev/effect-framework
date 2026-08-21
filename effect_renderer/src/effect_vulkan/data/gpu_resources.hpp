#ifndef EFFECT_VULKAN_RENDER_DATA_HPP
#define EFFECT_VULKAN_RENDER_DATA_HPP

#include "effect_common/gen_vec/gen_vec.hpp"
#include "effect_renderer/common.hpp"
#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/common.hpp"
#include "effect_vulkan/descriptors/descriptor_pool.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/image/colour_attachment.hpp"
#include "effect_vulkan/image/depth_attachment.hpp"
#include "effect_vulkan/image/image.hpp"
#include "effect_vulkan/pipeline/graphics_pipeline.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include "effect_vulkan/swapchain/swapchain.hpp"
#include "effect_vulkan/texture/sampler.hpp"
#include "vulkan/vulkan.hpp"
#include <algorithm>

namespace effect::renderer::vulkan {

struct ResourceID {
    common::GenIndex index{};
};

struct GPUResourcesDesc {
    SwapchainInfo swapchain_info{};
    ViewportInfo viewport_info{};
};

class GPUResources {
  public:
    GPUResources(const Device& device, SwapchainInfo swapchain_info,
                 ViewportInfo viewport_info, DescriptorPool pool,
                 DescriptorSet set)
        : m_device(device), m_descriptor_pool{std::move(pool)},
          m_tex_sampler_set{std::move(set)}, m_swapchain_info{swapchain_info},
          m_viewport_info{viewport_info} {}

    /// Takes a copy of the device reference
    static GPUResources build(const Device& device,
                              const GPUResourcesDesc& desc);

    PipelineID create_pipeline(const PipelineDesc& desc);
    ImageID create_image(const ImageDesc& desc);
    BufferID create_buffer(const BufferDesc& desc);
    SamplerID create_sampler(const SamplerDesc& desc);
    DescriptorSetID create_descriptor_set(const DescriptorSetDesc& desc);
    ColourAttachmentID
    create_colour_attachment(const ColourAttachmentDesc& desc);
    DepthAttachmentID create_depth_attachment(const DepthAttachmentDesc& desc);
    GraphicsPipelineID
    create_graphics_pipeline(const GraphicsPipelineDesc& desc);

    std::optional<Pipeline&> get(const PipelineID& id) {
        return m_pipelines.get(id.idx);
    }
    std::optional<Image&> get(const ImageID& id) {
        return m_images.get(id.idx);
    }
    std::optional<UnmanagedBuffer&> get(const BufferID& id) {
        return m_buffers.get(id.idx);
    }
    std::optional<Sampler&> get(const SamplerID& id) {
        return m_samplers.get(id.idx);
    }
    std::optional<DescriptorSet&> get(const DescriptorSetID& id) {
        return m_descriptor_sets.get(id.idx);
    }

    std::optional<DepthAttachment&> get(const DepthAttachmentID& id) {
        return m_depth_attachments.get(id.idx);
    }

    std::optional<ColourAttachment&> get(const ColourAttachmentID& id) {
        return m_colour_attachments.get(id.idx);
    }

    void destroy_pipeline(const PipelineID& id);
    void destroy_image(const ImageID& id);
    void destroy_buffer(const BufferID& id);
    void destroy_sampler(const SamplerID& id);
    void destroy_descriptor_set(const DescriptorSetID& id);
    void destroy_depth_attachment(const DepthAttachmentID& id);
    void destroy_colour_attachment(const ColourAttachmentID& id);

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
    GraphicsPipeline build_graphics_pipeline(const GraphicsPipelineDesc& desc);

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
    DescriptorPool m_descriptor_pool;
    DescriptorSet m_tex_sampler_set;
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
