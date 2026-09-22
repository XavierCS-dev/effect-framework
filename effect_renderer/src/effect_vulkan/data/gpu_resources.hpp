#ifndef EFFECT_VULKAN_RENDER_DATA_HPP
#define EFFECT_VULKAN_RENDER_DATA_HPP

#include "effect_assets/image/image_data.hpp"
#include "effect_common/gen_vec/gen_vec.hpp"
#include "effect_renderer/common.hpp"
#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/common.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/image/colour_attachment.hpp"
#include "effect_vulkan/image/depth_attachment.hpp"
#include "effect_vulkan/image/image.hpp"
#include "effect_vulkan/pipeline/compute_pipeline.hpp"
#include "effect_vulkan/pipeline/graphics_pipeline.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include "effect_vulkan/swapchain/swapchain.hpp"
#include "effect_vulkan/texture/sampler.hpp"
#include "vulkan/vulkan.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <span>

namespace effect::renderer::vulkan {

struct GPUResourcesDesc {
    SwapchainInfo swapchain_info{};
    ViewportInfo viewport_info{};
};

class GPUResources {
  public:
    GPUResources(const Device& device, TransferQueue& transfer_queue,
                 SwapchainInfo swapchain_info, ViewportInfo viewport_info,
                 std::array<BindingSet, ImageCapabilities::MaxCapabilities>
                     descriptor_sets)
        : m_device(device), m_transfer_queue{transfer_queue},
          m_descriptor_sets{descriptor_sets}, m_swapchain_info{swapchain_info},
          m_viewport_info{viewport_info} {}

    BindingSet get_descriptor_set(ImageCapability capability);

    GPUResources(GPUResources&&) = delete;
    GPUResources(const GPUResources&) = delete;
    GPUResources& operator=(GPUResources&&) = delete;
    GPUResources& operator=(const GPUResources&) = delete;

    /// Takes a copy of the device reference
    static std::unique_ptr<GPUResources> build(const Device& device,
                                               TransferQueue& transfer_queue,
                                               const GPUResourcesDesc& desc);

    ImageID create_texture(const TextureDesc& desc);
    ImageID create_image(const ImageDesc& desc, const ImageScaling& scaling);
    BufferID create_buffer(const BufferDesc& desc);
    SamplerID create_sampler(const SamplerDesc& desc);
    PipelineID create_graphics_pipeline(const GraphicsPipelineDesc& desc);
    PipelineID create_compute_pipeline(const ComputePipelineDesc& desc);

    template <typename Self>
    std::optional<Pipeline&> get(this Self&& self, const PipelineID& id);
    template <typename Self>
    std::optional<Image&> get(this Self&& self, const ImageID& id);
    template <typename Self>
    std::optional<UnmanagedBuffer&> get(this Self&& self, const BufferID& id);
    template <typename Self>
    std::optional<Sampler&> get(this Self&& self, const SamplerID& id);

    vk::DeviceAddress get_buffer_address(BufferID buffer);

    template <typename T>
    void write_buffer(std::span<const T> src, BufferID buffer,
                      size_t byte_offset);

    void write_image(const assets::ImageData& src, ImageID dst);

    void destroy_pipeline(const PipelineID& id);
    void destroy_image(const ImageID& id);
    void destroy_buffer(const BufferID& id);
    void destroy_sampler(const SamplerID& id);

    /// Resize any images which are scaled to the swapchain
    void set_swapchain_info(const SwapchainInfo& info);
    /// Resize any images which are scaled to the viewport
    void set_viewport_info(const ViewportInfo& info);

    void destroy();

  private:
    void update_sampler_set(const SamplerID& id);
    void update_descriptors(const ImageID& id,
                            std::span<const ImageCapability> capabilities);
    void update_swapchain_scaled_images();
    void update_viewport_scaled_images();

    Image build_image(const ImageDesc& desc);
    UnmanagedBuffer build_buffer(const BufferDesc& desc);
    Sampler build_sampler(const SamplerDesc& desc);
    Pipeline build_graphics_pipeline(const GraphicsPipelineDesc& desc);
    Pipeline build_compute_pipeline(const ComputePipelineDesc& desc);

    void free_pipeline(Pipeline& pipeline);
    void free_image(Image& image);
    void free_buffer(UnmanagedBuffer& buffer);
    void free_sampler(Sampler& sampler);

    vk::Extent3D get_extent(vk::Extent3D extent, ImageScaling scaling);

    const Device& m_device;
    TransferQueue& m_transfer_queue;
    std::array<BindingSet, ImageCapabilities::MaxCapabilities>
        m_descriptor_sets{};
    SwapchainInfo m_swapchain_info{};
    ViewportInfo m_viewport_info{};
    common::GenVec<Pipeline> m_pipelines{};
    common::GenVec<Image> m_images{};
    common::GenVec<UnmanagedBuffer> m_buffers{};
    common::GenVec<Sampler> m_samplers{};
    std::vector<ScaledImage> m_swapchain_scaled_images{};
    std::vector<ScaledImage> m_viewport_scaled_images{};
};
template <typename Self>
std::optional<Pipeline&> GPUResources::get(this Self&& self,
                                           const PipelineID& id) {
    return self.m_pipelines.get(id.idx);
}

template <typename Self>
std::optional<Image&> GPUResources::get(this Self&& self, const ImageID& id) {
    return self.m_images.get(id.idx);
}

template <typename Self>
std::optional<UnmanagedBuffer&> GPUResources::get(this Self&& self,
                                                  const BufferID& id) {
    return self.m_buffers.get(id.idx);
}

template <typename Self>
std::optional<Sampler&> GPUResources::get(this Self&& self,
                                          const SamplerID& id) {
    return self.m_samplers.get(id.idx);
}

template <typename T>
void GPUResources::write_buffer(std::span<const T> src, BufferID buffer,
                                size_t byte_offset) {
    auto dst = m_buffers.get(buffer.idx);
    std::span<const std::byte> byte_data(
        reinterpret_cast<const std::byte*>(src.data()), src.size_bytes());
    if (dst) {
        auto write_size = byte_data.size_bytes();
        if (write_size > dst->allocation_info.size) {
            write_size += write_size / 2;
            m_transfer_queue.resize_buffer(m_device, *dst, write_size);
        }
        m_transfer_queue.transfer_copy_less(m_device, byte_data, *dst,
                                            byte_offset);
    } else {
        effect::log_err(std::format("Failed to write to buffer, no such buffer "
                                    "with idx: {}, gen: {}",
                                    buffer.idx.index, buffer.idx.generation),
                        std::source_location::current(), true);
    }
}

} // namespace effect::renderer::vulkan

#endif
