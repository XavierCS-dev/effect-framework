#ifndef EFFECT_RENDERER_RENDER_CONTEXT_HPP
#define EFFECT_RENDERER_RENDER_CONTEXT_HPP

#include "effect_renderer/common.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/image/image.hpp"
#include "vulkan/vulkan.hpp"
#include <optional>
#include <span>
#include <vector>

namespace effect::renderer {

struct ColourAttachmentInfo {
    ImageID attachment;
    vk::AttachmentLoadOp load_op{};
    vk::ClearColorValue clear_value{};
};

struct DepthAttachmentInfo {
    ImageID attachment;
    vk::AttachmentLoadOp load_op{};
};

class RenderContext {
  public:
    RenderContext(vulkan::GPUResources& gpu_resources, vk::CommandBuffer cmd,
                  vk::ImageView swapchain_image, vulkan::Pipeline pipeline,
                  vk::Extent2D swapchain_exent)
        : command_buffer{cmd}, swapchain_image{swapchain_image},
          pipeline{pipeline}, swapchain_extent{swapchain_exent},
          m_gpu_resources{gpu_resources} {}

    const vulkan::UnmanagedBuffer& get(BufferID buffer);
    const vulkan::Image& get(ImageID image);

    vk::DeviceAddress get_buffer_address(BufferID buffer);

    vk::RenderingAttachmentInfo
    colour_rendering_attachment_info(ImageID attachment,
                                     vk::AttachmentLoadOp load_op,
                                     vk::ClearColorValue clear_colour = {});

    vk::RenderingAttachmentInfo
    depth_rendering_attachment_info(ImageID attachment,
                                    vk::AttachmentLoadOp load_op);

    vk::Extent2D render_extent(ImageID atttachment);

    vk::Viewport viewport(vk::Extent2D extent);

    void bind_descriptors(vk::PipelineBindPoint bind_point);

    void bind_pipeline(vk::PipelineBindPoint bind_point);

    vk::CommandBuffer command_buffer;
    vk::ImageView swapchain_image;
    vulkan::Pipeline pipeline;
    vk::Extent2D swapchain_extent{};

  private:
    vulkan::GPUResources& m_gpu_resources;
};

} // namespace effect::renderer

#endif
