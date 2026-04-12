#include "effect_renderer/scene_data/scene_data.hpp"
#include "effect_vulkan/constants.hpp"

using namespace effect::renderer::vulkan;

effect::renderer::SceneData
effect::renderer::SceneData::build(const SceneDataDesc& desc) {

    auto vertex_buffer = Buffer<renderer::Vertex>::build_managed(BufferDesc{
        .device = desc.device, .initial_size = 1, .type = BufferType::eVertex});
    auto index_buffer = Buffer<renderer::Index>::build_managed(BufferDesc{
        .device = desc.device, .initial_size = 1, .type = BufferType::eIndex});

    auto texture_pool = TexturePool::build(TexturePoolDesc{
        .device = desc.device, .texture_limit = 16000, .sampler_limit = 16000});

    auto target_image =
        DrawImage::build(DrawImageDesc{.device = desc.device,
                                       .extent = desc.target_extent,
                                       .format = vk::Format::eR8G8B8A8Srgb,
                                       .filter = vk::Filter::eLinear});

    auto pipeline = Pipeline::build(PipelineDesc{
        .device = desc.device,
        .type = PipelineType::eDraw,
        .out_attachment_format = vk::Format::eR8G8B8A8Srgb,
        .shaders = {ShaderStage{.stage = vk::ShaderStageFlagBits::eVertex,
                                .path = "triangle.spv",
                                .entry_point = "vertMain"},
                    ShaderStage{.stage = vk::ShaderStageFlagBits::eFragment,
                                .path = "triangle_frag.spv",
                                .entry_point = "fragMain"}},
        .layouts = {texture_pool.descriptor_set().layout}});

    return {std::move(vertex_buffer), std::move(index_buffer),
            std::move(target_image), std::move(pipeline),
            std::move(texture_pool)};
}
