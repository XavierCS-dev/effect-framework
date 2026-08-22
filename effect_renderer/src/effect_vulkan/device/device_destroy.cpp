#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/device/device.hpp"

using namespace effect::renderer::vulkan;
using namespace effect::renderer;

void Device::destroy_pipeline(Pipeline& pipeline) const {
    m_device.destroyPipelineLayout(pipeline.layout);
    m_device.destroyPipeline(pipeline.pipeline);
}

void Device::destroy_image(Image& image) const {
    m_device.destroyImageView(image.image_view);
    vmaDestroyImage(m_allocator, image.image, image.allocation);
}

void Device::destroy_buffer(UnmanagedBuffer& buffer) const {
    vmaDestroyBuffer(m_allocator, buffer.buffer, buffer.allocation);
    buffer.buffer = nullptr;
    buffer.allocation = {};
    buffer.allocation_info = {};
    buffer.item_size = 0;
}

void Device::destroy_sampler(Sampler& sampler) const {
    m_device.destroySampler(sampler.sampler);
}

void Device::destroy_descriptor_set(DescriptorSet& descriptor_set) const {
    m_device.freeDescriptorSets(m_pool, descriptor_set.set);
}

void Device::destroy_descriptor_set_layout(DescriptorSetLayout& layout) const {
    m_device.destroyDescriptorSetLayout(layout.layout);
}
