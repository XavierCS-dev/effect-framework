#ifndef EFFECT_RENDERER_RENDERPASS_HPP
#define EFFECT_RENDERER_RENDERPASS_HPP

#include "effect_common/gen_vec/gen_vec.hpp"
#include "effect_renderer/common.hpp"
#include "effect_renderer/rendergraph/render_resource.hpp"
#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/image/image.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include <cstdint>
#include <functional>
#include <string>
#include <string_view>
#include <unordered_map>

namespace effect::renderer {

struct RenderContext {
    vulkan::Image get(ImageHandle handle);
    vulkan::UnmanagedBuffer get(BufferHandle handle);

    common::GenVec<vulkan::UnmanagedBuffer>& buffers;
    common::GenVec<vulkan::Image>& images;
};

struct RenderJob {
    RenderContext context;
    std::function<void(RenderContext&)> func{};
    vulkan::Pipeline& pipeline;
};

// TODO: Split into Graphics and compute pass instead of using pass type, as
// some options don't make sense for a compute pass
class GraphicsPass {
  public:
    std::string_view name() const { return m_name; }

    GraphicsPass(std::string_view name) : m_name{std::string(name)} {}

    // TODO: Customise parameters as makes sense for each resource, think in
    // terms of what I will do with the resources, not all the possible random
    // combinations a user should / shouldn't be able to do. Make bad state
    // impossible to represent
    GraphicsPass& add_storage_buffer(std::string_view resource,
                                     ShaderStage stage, ShaderAccess access);
    GraphicsPass& add_vertex_buffer(std::string_view resource);
    GraphicsPass& add_index_buffer(std::string_view resource);

    // Access doesn't really make sense for colour and depth attachment, maybe
    // attachment usage should be created?
    GraphicsPass& add_colour_attachment(std::string_view resource,
                                        RenderAttachmentUsage usage);
    GraphicsPass& add_depth_attachment(std::string_view resource,
                                       RenderAttachmentUsage usage);

    GraphicsPass& add_swapchain_image(RenderAttachmentUsage usage);

    GraphicsPass& set_callback(std::function<void(RenderContext&)> callback);

    void set_pipeline(std::string_view pipeline);

  private:
    std::string m_name{};
    std::unordered_map<std::string, ResourceUsage> m_usages{};
    std::string m_pipeline{};
    std::function<void(RenderContext&)> m_callback{};
};

} // namespace effect::renderer

#endif
