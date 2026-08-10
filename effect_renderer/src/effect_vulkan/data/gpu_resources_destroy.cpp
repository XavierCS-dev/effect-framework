#include "effect_vulkan/data/gpu_resources.hpp"

using namespace effect::renderer::vulkan;
using namespace effect::renderer;

void GPUResources::m_destroy_pipeline(const Device& device,
                                      Pipeline& pipeline) {
    device.device().destroyPipelineLayout(pipeline.m_layout);
    device.device().destroyPipeline(pipeline.m_pipeline);
}

void GPUResources::m_destroy_image(const Device& device, Image& image) {
    if (!image.m_alive) {
        effect::log_err("Attempted double free of texture!",
                        std::source_location::current(), true);
    }
    image.m_alive = false;
    device.device().destroyImageView(image.m_image_view);
    vmaDestroyImage(device.allocator(), image.m_image, image.m_allocation);
}

void GPUResources::m_destroy_buffer(const Device& device,
                                    UnmanagedBuffer& buffer) {
    if (!buffer.m_alive) {
        return;
    }
    vmaDestroyBuffer(device.allocator(), buffer.m_buffer, buffer.m_allocation);
    buffer.m_buffer = nullptr;
    buffer.m_allocation = {};
    buffer.m_allocation_info = {};
    buffer.m_alive = false;
    buffer.m_item_size = 0;
}

void GPUResources::m_destroy_sampler(const Device& device, Sampler& sampler) {
    device.device().destroySampler(sampler.m_sampler);
}

void GPUResources::m_destroy_descriptor_set(const Device& device,
                                            DescriptorSet& descriptor_set) {
    device.device().destroy(descriptor_set.layout);
}
