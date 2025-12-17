#include "effect_vulkan/descriptors/descriptor_pool.h"
#include "effect_vulkan/descriptors/descriptor_pool_builder.h"
#include "effect_vulkan/descriptors/descriptor_set_builder.h"
#include "effect_vulkan/scene/render_scene_builder.h"
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

RenderScene RenderSceneBuilder::build(const Device& device) {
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

    // TODO: init pipelines etc
}
