#include "effect_vulkan/buffers/buffer_builder.h"
#include "effect_vulkan/descriptors/descriptor_pool_builder.h"
#include "effect_vulkan/descriptors/descriptor_set_builder.h"
#include "effect_vulkan/image/draw_image_builder.h"
#include "effect_vulkan/pipeline/pipeline_builder.h"
#include "effect_vulkan/scene/scene_data.h"
#include "effect_vulkan/scene/scene_data_builder.h"
#include "effect_vulkan/texture/texture_pool_builder.h"
#include <vulkan/vulkan_enums.hpp>

using namespace effect::api::vulkan;

SceneData SceneDataBuilder::build(const Device& device) {
    auto descriptor_pool =
        DescriptorPoolBuilder{}
            .add_pool_size(
                vk::DescriptorPoolSize{}.setDescriptorCount(1).setType(
                    vk::DescriptorType::eUniformBuffer))
            .set_flags(vk::DescriptorPoolCreateFlagBits::eUpdateAfterBind)
            .build(device);
    auto binding = vk::DescriptorSetLayoutBinding{}
                       .setBinding(0)
                       .setDescriptorCount(1)
                       .setDescriptorType(vk::DescriptorType::eUniformBuffer)
                       .setStageFlags(vk::ShaderStageFlagBits::eAllGraphics);
    auto layout_info =
        vk::DescriptorSetLayoutCreateInfo{}.setBindings(binding).setFlags(
            vk::DescriptorSetLayoutCreateFlagBits::eUpdateAfterBindPool);
    auto descriptor_set =
        DescriptorSetBuilder{}.set_layout_info(layout_info).build(device);
    descriptor_pool.allocate_descriptor_set(device, descriptor_set);

    auto vertex_buffer = BufferBuilder{}
                             .set_initial_size(128000)
                             .set_buffer_type(BufferType::eVertex)
                             .build(device);
    auto index_buffer = BufferBuilder{}
                            .set_initial_size(128000)
                            .set_buffer_type(BufferType::eIndex)
                            .build(device);

    auto instance_buffer = BufferBuilder{}
                               .set_initial_size(128000)
                               .set_buffer_type(BufferType::eGeneral)
                               .build(device);

    auto uniform_buffer = BufferBuilder{}
                              .set_initial_size(256)
                              .set_buffer_type(BufferType::eUniform)
                              .build(device);

    auto texture_pool = TexturePoolBuilder{}
                            .set_sampler_limit(1000000)
                            .set_texture_limit(1000000)
                            .build(device);

    auto target_image = DrawImageBuilder{}
                            .set_extent(target_extent)
                            .set_filtering(vk::Filter::eLinear)
                            .set_format(vk::Format::eR8G8B8A8Srgb)
                            .build(device);
    auto pipeline =
        PipelineBuilder{}
            .add_layout(texture_pool.descriptor_set().layout)
            .add_layout(descriptor_set.layout)
            .set_out_attachment_format(vk::Format::eR8G8B8A8Srgb)
            .set_pipeline_type(PipelineType::eDraw)
            .add_shader(ShaderStage{}
                            .set_entry_point("vertMain")
                            .set_path("triangle.spv")
                            .set_stage(vk::ShaderStageFlagBits::eVertex))
            .add_shader(ShaderStage{}
                            .set_entry_point("fragMain")
                            .set_path("triangle.spv")
                            .set_stage(vk::ShaderStageFlagBits::eFragment))
            .build(device);

    return {std::move(vertex_buffer),
            std::move(index_buffer),
            std::move(instance_buffer),
            std::move(uniform_buffer),
            std::move(target_image),
            std::move(pipeline),
            std::move(texture_pool),
            std::move(descriptor_pool),
            descriptor_set};
}
