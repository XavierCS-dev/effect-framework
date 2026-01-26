#include "effect_renderer/primitives/render_instance_data.hpp"
#include "effect_renderer/primitives/vertex.hpp"
#include "effect_vulkan/buffers/buffer_allocator.h"
#include "effect_vulkan/buffers/buffer_builder.h"
#include "effect_vulkan/constants.h"
#include "effect_vulkan/descriptors/descriptor_pool_builder.h"
#include "effect_vulkan/descriptors/descriptor_set_builder.h"
#include "effect_vulkan/image/draw_image_builder.h"
#include "effect_vulkan/pipeline/graphics_pipeline_builder.h"
#include "effect_vulkan/scene/scene_data_builder.h"
#include "effect_vulkan/texture/texture_pool_builder.h"
#include <effect_renderer/primitives/uniform_data.hpp>
#include <utility>
#include <vulkan/vulkan_enums.hpp>

using namespace effect::api::vulkan;

effect::renderer::SceneData SceneDataBuilder::build(const Device& device) {

    auto vertex_buffer = BufferBuilder<renderer::Vertex>{}
                             .set_initial_size(1)
                             .set_buffer_type(BufferType::eVertex)
                             .build_managed(device);
    auto index_buffer = BufferBuilder<uint32_t>{}
                            .set_initial_size(1)
                            .set_buffer_type(BufferType::eIndex)
                            .build_managed(device);
    auto staging_buffer = BufferBuilder<uint8_t>{}
                              .set_initial_size(1)
                              .set_buffer_type(BufferType::eStaging)
                              .build_managed(device);

    auto instance_buffer_builder = BufferBuilder<renderer::RenderInstanceData>{}
                                       .set_initial_size(1)
                                       .set_buffer_type(BufferType::eGeneral);

    auto instance_buffer_allocator =
        BufferAllocator<renderer::RenderInstanceData>{1};

    auto uniform_buffer_builder = BufferBuilder<renderer::UniformData>{}
                                      .set_initial_size(1)
                                      .set_buffer_type(BufferType::eUniform);

    auto uniform_buffer_allocator = BufferAllocator<renderer::UniformData>{1};

    auto descriptor_pool_builder =
        DescriptorPoolBuilder{}
            .add_pool_size(
                vk::DescriptorPoolSize{}.setDescriptorCount(1).setType(
                    vk::DescriptorType::eUniformBuffer))
            .set_flags(vk::DescriptorPoolCreateFlagBits::eUpdateAfterBind);
    auto binding = vk::DescriptorSetLayoutBinding{}
                       .setBinding(0)
                       .setDescriptorCount(1)
                       .setDescriptorType(vk::DescriptorType::eUniformBuffer)
                       .setStageFlags(vk::ShaderStageFlagBits::eAllGraphics);
    auto layout_info =
        vk::DescriptorSetLayoutCreateInfo{}.setBindings(binding).setFlags(
            vk::DescriptorSetLayoutCreateFlagBits::eUpdateAfterBindPool);
    auto descriptor_set_builder =
        DescriptorSetBuilder{}.set_layout_info(layout_info);

    std::vector<effect::renderer::SceneData::FrameData> frame_data{};
    for (uint32_t i = 0; i < FRAMES_IN_FLIGHT; ++i) {
        frame_data.emplace_back(instance_buffer_builder.build_unmanaged(device),
                                uniform_buffer_builder.build_unmanaged(device),
                                descriptor_pool_builder.build(device),
                                descriptor_set_builder.build(device));
        auto& frame = frame_data[i];
        frame.descriptor_pool.allocate_descriptor_set(device,
                                                      frame.descriptor_set);
    }

    auto texture_pool = TexturePoolBuilder{}
                            .set_sampler_limit(16000)
                            .set_texture_limit(16000)
                            .build(device);

    auto target_image = DrawImageBuilder{}
                            .set_extent(target_extent)
                            .set_filtering(vk::Filter::eLinear)
                            .build(device);

    auto pipeline =
        GraphicsPipelineBuilder{}
            .add_layout(frame_data[0].descriptor_set.layout)
            .add_layout(texture_pool.descriptor_set().layout)
            .set_out_attachment_format(vk::Format::eR8G8B8A8Srgb)
            .set_pipeline_type(GraphicsPipelineType::eDraw)
            .add_shader(ShaderStage{}
                            .set_entry_point("vertMain")
                            .set_path("triangle.spv")
                            .set_stage(vk::ShaderStageFlagBits::eVertex))
            .add_shader(ShaderStage{}
                            .set_entry_point("fragMain")
                            .set_path("triangle_frag.spv")
                            .set_stage(vk::ShaderStageFlagBits::eFragment))
            .build(device);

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
        device.device().updateDescriptorSets(uniform_desc_write, {});
    }

    return {std::move(vertex_buffer),
            std::move(index_buffer),
            std::move(target_image),
            std::move(pipeline),
            std::move(texture_pool),
            std::move(instance_buffer_allocator),
            std::move(uniform_buffer_allocator),
            std::move(staging_buffer),
            std::move(frame_data)};
}
