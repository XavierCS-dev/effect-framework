#include "effect_renderer/common.hpp"
#include "effect_renderer/rendergraph/render_resource.hpp"
#include "effect_renderer/rendergraph/renderpass.hpp"
#include <string>
#include <string_view>

using namespace effect::renderer;

GraphicsPass& GraphicsPass::add_storage_buffer(BufferID buffer,
                                               ShaderStage stage,
                                               ShaderAccess access) {
    ResourceUsage usage{
        .usage = ShaderUsage::eStorageBuffer, .stage = stage, .access = access};
    m_buffer_usages.emplace_back(buffer, usage);
    return *this;
}

GraphicsPass& GraphicsPass::add_vertex_buffer(BufferID buffer) {
    ResourceUsage usage{.usage = ShaderUsage::eVertexBuffer,
                        .stage = ShaderStage::eVertex,
                        .access = ShaderAccess::eRead};
    m_buffer_usages.emplace_back(buffer, usage);
    return *this;
}

GraphicsPass& GraphicsPass::add_index_buffer(BufferID buffer) {
    ResourceUsage usage{.usage = ShaderUsage::eIndexBuffer,
                        .stage = ShaderStage::eVertex,
                        .access = ShaderAccess::eRead};
    m_buffer_usages.emplace_back(buffer, usage);
    return *this;
}

GraphicsPass& GraphicsPass::add_colour_attachment(ColourAttachmentID attachment,
                                                  RenderAttachmentUsage usage) {
    ResourceUsage resource_usage{
        .usage = ShaderUsage::eColourAttachment,
        .stage = ShaderStage::eFragment,
        .access = usage == RenderAttachmentUsage::eRenderTarget
                      ? ShaderAccess::eWrite
                      : ShaderAccess::eRead};
    m_colour_attachment_usages.emplace_back(attachment, resource_usage);
    return *this;
}

GraphicsPass& GraphicsPass::add_depth_attachment(DepthAttachmentID attachment,
                                                 RenderAttachmentUsage usage) {
    ResourceUsage resource_usage{
        .usage = ShaderUsage::eDepthAttachment,
        .stage = ShaderStage::eFragment,
        .access = usage == RenderAttachmentUsage::eRenderTarget
                      ? ShaderAccess::eWrite
                      : ShaderAccess::eRead};
    m_depth_attachment_usages.emplace_back(attachment, resource_usage);
    return *this;
}

GraphicsPass& GraphicsPass::add_swapchain_image(RenderAttachmentUsage usage) {
    ResourceUsage resource_usage{
        .usage = ShaderUsage::eDepthAttachment,
        .stage = ShaderStage::eFragment,
        .access = usage == RenderAttachmentUsage::eRenderTarget
                      ? ShaderAccess::eWrite
                      : ShaderAccess::eRead};
    m_swapchain_image_usages.emplace_back(resource_usage);
    return *this;
}

GraphicsPass&
GraphicsPass::set_callback(std::function<void(RenderContext&)> callback) {
    m_callback = callback;
    return *this;
}
