#include "effect_common/debug/logger.hpp"
#include "effect_renderer/common.hpp"
#include "effect_renderer/rendergraph/render_resource.hpp"
#include "effect_renderer/rendergraph/renderpass.hpp"
#include "vulkan/vulkan.hpp"

using namespace effect::renderer;

RenderPass&& ComputePass::consume() { return std::move(m_pass); }

void ComputePass::add_storage_buffer(uint32_t buffer, ShaderAccess access) {
    vk::AccessFlags2 accesses{};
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

    m_pass.buffers.insert(
        {buffer,
         BufferUsage{.stages = vk::PipelineStageFlagBits2::eComputeShader,
                     .access = accesses}});
}

void ComputePass::add_storage_image(uint32_t image, ShaderAccess access) {
    vk::AccessFlags2 accesses{};
    switch (access) {
    case ShaderAccess::eRead:
        accesses = vk::AccessFlagBits2::eShaderStorageRead;
        break;
    case ShaderAccess::eWrite:
        accesses = vk::AccessFlagBits2::eShaderStorageWrite;
        break;
    case ShaderAccess::eReadWrite:
        accesses = vk::AccessFlagBits2::eShaderStorageRead |
                   vk::AccessFlagBits2::eShaderStorageWrite;
        break;
    }

    m_pass.images.insert(
        {image, ImageUsage{.layout = vk::ImageLayout::eGeneral,
                           .stages = vk::PipelineStageFlagBits2::eComputeShader,
                           .access = accesses}});
}

void ComputePass::set_callback(std::function<void(RenderContext&)> callback) {
    m_pass.callback = callback;
}

void ComputePass::set_pipeline(uint32_t pipeline) {
    m_pass.pipeline = pipeline;
}

RenderPass&& GraphicsPass::consume() { return std::move(m_pass); }

void GraphicsPass::add_storage_buffer(uint32_t buffer,
                                      GraphicsShaderStage stage,
                                      ShaderAccess access) {
    vk::PipelineStageFlags2 stages{};
    vk::AccessFlags2 accesses{};

    switch (stage) {
    case GraphicsShaderStage::eVertex:
        stages = vk::PipelineStageFlagBits2::eVertexShader;
        break;
    case GraphicsShaderStage::eFragment:
        stages = vk::PipelineStageFlagBits2::eFragmentShader;
        break;
    case GraphicsShaderStage::eVertexAndFragment:
        stages = vk::PipelineStageFlagBits2::eVertexShader |
                 vk::PipelineStageFlagBits2::eFragmentShader;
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

    m_pass.buffers.insert(
        {buffer, BufferUsage{.stages = stages, .access = accesses}});
}

void GraphicsPass::add_vertex_buffer(uint32_t buffer) {
    m_pass.buffers.insert(
        {buffer,
         BufferUsage{.stages = vk::PipelineStageFlagBits2::eVertexInput,
                     .access = vk::AccessFlagBits2::eVertexAttributeRead}});
}

void GraphicsPass::add_index_buffer(uint32_t buffer) {
    m_pass.buffers.insert(
        {buffer, BufferUsage{.stages = vk::PipelineStageFlagBits2::eIndexInput,
                             .access = vk::AccessFlagBits2::eIndexRead}});
}

void GraphicsPass::add_colour_attachment(uint32_t attachment,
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

    m_pass.images.insert({attachment, resource_usage});
}

void GraphicsPass::add_depth_attachment(uint32_t attachment,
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

    m_pass.images.insert({attachment, resource_usage});
}

void GraphicsPass::add_swapchain_image() {
    ImageUsage image_usage{
        .layout = vk::ImageLayout::eColorAttachmentOptimal,
        .stages = vk::PipelineStageFlagBits2::eColorAttachmentOutput,
        .access = vk::AccessFlagBits2::eColorAttachmentWrite};
    m_pass.swapchain_image = image_usage;
}

void GraphicsPass::set_callback(std::function<void(RenderContext&)> callback) {
    m_pass.callback = callback;
}

void GraphicsPass::set_pipeline(uint32_t pipeline) {
    m_pass.pipeline = pipeline;
}
