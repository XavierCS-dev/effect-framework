#include "effect_common/debug/logger.hpp"
#include "effect_renderer/common.hpp"
#include "effect_renderer/rendergraph/render_resource.hpp"
#include "effect_renderer/rendergraph/renderpass.hpp"
#include "vulkan/vulkan.hpp"
#include <string>
#include <string_view>

using namespace effect::renderer;

void GraphicsPass::add_storage_buffer(std::string_view buffer,
                                      ShaderStage stage, ShaderAccess access) {
    vk::PipelineStageFlags2 stages{};
    vk::AccessFlags2 accesses{};

    switch (stage) {
    case ShaderStage::eVertex:
        stages = vk::PipelineStageFlagBits2::eVertexShader;
        break;
    case ShaderStage::eFragment:
        stages = vk::PipelineStageFlagBits2::eFragmentShader;
        break;
    }

    switch (access) {
    case ShaderAccess::eRead:
        accesses = vk::AccessFlagBits2::eShaderRead;
        break;
    case ShaderAccess::eWrite:
        accesses = vk::AccessFlagBits2::eShaderWrite;
        break;
    case ShaderAccess::eReadWrite:
        accesses = vk::AccessFlagBits2::eShaderRead |
                   vk::AccessFlagBits2::eShaderWrite;
        break;
    }

    m_buffers.insert(
        {buffer, BufferUsage{.stages = stages, .access = accesses}});
}

void GraphicsPass::add_vertex_buffer(std::string_view buffer) {
    m_buffers.insert(
        {buffer,
         BufferUsage{.stages = vk::PipelineStageFlagBits2::eVertexInput,
                     .access = vk::AccessFlagBits2::eVertexAttributeRead}});
}

void GraphicsPass::add_index_buffer(std::string_view buffer) {
    m_buffers.insert(
        {buffer, BufferUsage{.stages = vk::PipelineStageFlagBits2::eIndexInput,
                             .access = vk::AccessFlagBits2::eIndexRead}});
}

void GraphicsPass::add_colour_attachment(std::string_view attachment,
                                         RenderAttachmentUsage usage) {

    ImageUsage resource_usage;
    switch (usage) {
    case RenderAttachmentUsage::eLocalRead:
        resource_usage.layout = vk::ImageLayout::eRenderingLocalRead;
        resource_usage.stages = vk::PipelineStageFlagBits2::eFragmentShader;
        resource_usage.access = vk::AccessFlagBits2::eShaderStorageRead;
        break;
    case RenderAttachmentUsage::eRenderTarget:
        resource_usage.layout = vk::ImageLayout::eColorAttachmentOptimal;
        resource_usage.stages =
            vk::PipelineStageFlagBits2::eColorAttachmentOutput;
        resource_usage.access = vk::AccessFlagBits2::eColorAttachmentWrite;
        break;
    [[unlikely]]
    default:
        effect::log_err(std::format("{} has invalid usage!", attachment),
                        std::source_location::current(), true);
    }

    m_colour_attachments.insert({attachment, resource_usage});
}

void GraphicsPass::add_depth_attachment(std::string_view attachment,
                                        RenderAttachmentUsage usage) {
    ImageUsage resource_usage;
    switch (usage) {
    case RenderAttachmentUsage::eLocalRead:
        resource_usage.layout = vk::ImageLayout::eRenderingLocalRead;
        resource_usage.stages = vk::PipelineStageFlagBits2::eFragmentShader;
        resource_usage.access = vk::AccessFlagBits2::eShaderStorageRead;
        break;
    case RenderAttachmentUsage::eRenderTarget:
        resource_usage.layout = vk::ImageLayout::eDepthAttachmentOptimal;
        resource_usage.stages =
            vk::PipelineStageFlagBits2::eEarlyFragmentTests |
            vk::PipelineStageFlagBits2::eLateFragmentTests;
        resource_usage.access =
            vk::AccessFlagBits2::eDepthStencilAttachmentRead |
            vk::AccessFlagBits2::eDepthStencilAttachmentWrite;
        break;
    [[unlikely]]
    default:
        effect::log_err(std::format("{} has invalid usage!", attachment),
                        std::source_location::current(), true);
    }

    m_depth_attachments.insert({attachment, resource_usage});
}

void GraphicsPass::add_swapchain_image() {
    ImageUsage image_usage{
        .layout = vk::ImageLayout::eColorAttachmentOptimal,
        .stages = vk::PipelineStageFlagBits2::eColorAttachmentOutput,
        .access = vk::AccessFlagBits2::eColorAttachmentWrite};
    m_swapchain_image = image_usage;
}

void GraphicsPass::set_callback(
    std::function<void(GraphicsContext&)> callback) {
    m_callback = callback;
}

void GraphicsPass::set_pipeline(std::string_view pipeline) {
    m_pipeline = pipeline;
}
