#include "effect_vulkan/device/device.hpp"

using namespace effect::renderer::vulkan;
using namespace effect::renderer;

void Device::destroy_pipeline(Pipeline& pipeline) const {
    m_device.destroyPipelineLayout(pipeline.m_layout);
    m_device.destroyPipeline(pipeline.m_pipeline);
}

void Device::destroy_image(Image& image) const {
    if (!image.m_alive) {
        effect::log_err("Attempted double free of texture!",
                        std::source_location::current(), true);
    }
    image.m_alive = false;
    m_device.destroyImageView(image.m_image_view);
    vmaDestroyImage(m_allocator, image.m_image, image.m_allocation);
}

void Device::destroy_buffer(UnmanagedBuffer& buffer) const {
    if (!buffer.m_alive) {
        return;
    }
    vmaDestroyBuffer(m_allocator, buffer.m_buffer, buffer.m_allocation);
    buffer.m_buffer = nullptr;
    buffer.m_allocation = {};
    buffer.m_allocation_info = {};
    buffer.m_alive = false;
    buffer.m_item_size = 0;
}

void Device::destroy_sampler(Sampler& sampler) const {
    m_device.destroySampler(sampler.m_sampler);
}

void Device::destroy_descriptor_set(DescriptorSet& descriptor_set) const {
    m_device.destroy(descriptor_set.layout);
}
