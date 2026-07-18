#include "effect_renderer/rendergraph/renderpass.hpp"
#include <string>
#include <string_view>

using namespace effect::renderer;

RenderPass& RenderPass::add_storage_buffer(std::string_view resource,
                                           ShaderStage stage,
                                           ShaderAccess access) {
    ResourceUsage usage{
        .usage = ShaderUsage::eStorageBuffer, .stage = stage, .access = access};
    m_usages.insert({std::string(resource), usage});
    return *this;
}

RenderPass& RenderPass::add_vertex_buffer(std::string_view resource) {
    ResourceUsage usage{.usage = ShaderUsage::eVertexBuffer,
                        .stage = ShaderStage::eVertex,
                        .access = ShaderAccess::eRead};
    m_usages.insert({std::string(resource), usage});
    return *this;
}

RenderPass& RenderPass::add_index_buffer(std::string_view resource) {
    ResourceUsage usage{.usage = ShaderUsage::eIndexBuffer,
                        .stage = ShaderStage::eVertex,
                        .access = ShaderAccess::eRead};
    m_usages.insert({std::string(resource), usage});
    return *this;
}

RenderPass& RenderPass::add_colour_attachment(std::string_view resource,
                                              RenderAttachmentUsage usage) {
    ResourceUsage resource_usage{
        .usage = ShaderUsage::eColourAttachment,
        .stage = ShaderStage::eFragment,
        .access = usage == RenderAttachmentUsage::eRenderTarget
                      ? ShaderAccess::eWrite
                      : ShaderAccess::eRead};
    m_usages.insert({std::string(resource), resource_usage});
    return *this;
}

RenderPass& RenderPass::add_depth_attachment(std::string_view resource,
                                             RenderAttachmentUsage usage) {
    ResourceUsage resource_usage{
        .usage = ShaderUsage::eDepthAttachment,
        .stage = ShaderStage::eFragment,
        .access = usage == RenderAttachmentUsage::eRenderTarget
                      ? ShaderAccess::eWrite
                      : ShaderAccess::eRead};
    m_usages.insert({std::string(resource), resource_usage});
    return *this;
}

RenderPass&
RenderPass::set_callback(std::function<void(RenderContext&)> callback) {
    m_callback = callback;
    return *this;
}
