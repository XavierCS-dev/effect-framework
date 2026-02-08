#include "effect_renderer/scene_data/scene_data.hpp"
#include "effect_vulkan/constants.h"

using namespace effect::api::vulkan;

effect::renderer::SceneData
effect::renderer::SceneData::build(const SceneDataDesc& desc) {

    auto vertex_buffer = Buffer<renderer::Vertex>::build_managed(BufferDesc{
        .device = desc.device, .initial_size = 1, .type = BufferType::eVertex});
    auto index_buffer = Buffer<renderer::Index>::build_managed(BufferDesc{
        .device = desc.device, .initial_size = 1, .type = BufferType::eIndex});

    auto instance_buffer_desc = BufferDesc{
        .device = desc.device, .initial_size = 1, .type = BufferType::eGeneral};

    auto uniform_buffer_desc = BufferDesc{
        .device = desc.device, .initial_size = 1, .type = BufferType::eUniform};

    auto uniform_buffer_allocator = BufferAllocator<renderer::UniformData>{1};

    auto pool_desc = DescriptorPoolDesc{
        .device = desc.device,
        .sizes = {vk::DescriptorPoolSize{}.setDescriptorCount(1).setType(
            vk::DescriptorType::eUniformBuffer)},
        .flags = vk::DescriptorPoolCreateFlagBits::eUpdateAfterBind};
    auto binding = vk::DescriptorSetLayoutBinding{}
                       .setBinding(0)
                       .setDescriptorCount(1)
                       .setDescriptorType(vk::DescriptorType::eUniformBuffer)
                       .setStageFlags(vk::ShaderStageFlagBits::eAllGraphics);
    auto layout_info =
        vk::DescriptorSetLayoutCreateInfo{}.setBindings(binding).setFlags(
            vk::DescriptorSetLayoutCreateFlagBits::eUpdateAfterBindPool);

    auto set_desc =
        DescriptorSetDesc{.device = desc.device, .layout_info = layout_info};

    std::vector<effect::renderer::SceneData::FrameData> frame_data{};
    for (uint32_t i = 0; i < FRAMES_IN_FLIGHT; ++i) {
        frame_data.emplace_back(
            Buffer<renderer::RenderInstanceData>::build_unmanaged(
                instance_buffer_desc),
            Buffer<renderer::UniformData>::build_unmanaged(uniform_buffer_desc),
            DescriptorPool::build(pool_desc), DescriptorSet::build(set_desc),
            0);
        auto& frame = frame_data[i];
        frame.descriptor_pool.allocate_descriptor_set(desc.device,
                                                      frame.descriptor_set);
    }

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
        .layouts = {frame_data[0].descriptor_set.layout,
                    texture_pool.descriptor_set().layout}});

    for (auto& frame : frame_data) {
        auto uniform_desc_info = vk::DescriptorBufferInfo{}
                                     .setBuffer(frame.uniform_data.buffer())
                                     .setOffset(0)
                                     .setRange(vk::WholeSize);
        auto uniform_desc_write =
            vk::WriteDescriptorSet{}
                .setPBufferInfo(&uniform_desc_info)
                .setDstArrayElement(0)
                .setDstBinding(0)
                .setDescriptorCount(1)
                .setDescriptorType(vk::DescriptorType::eUniformBuffer)
                .setDstSet(frame.descriptor_set.set);
        desc.device.device().updateDescriptorSets(uniform_desc_write, {});
    }

    return {std::move(vertex_buffer), std::move(index_buffer),
            std::move(target_image),  std::move(pipeline),
            std::move(texture_pool),  std::move(uniform_buffer_allocator),
            std::move(frame_data)};
}
