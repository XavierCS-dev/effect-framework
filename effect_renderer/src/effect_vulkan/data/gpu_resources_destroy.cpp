#include "effect_vulkan/data/gpu_resources.hpp"

using namespace effect::renderer;
using namespace effect::renderer::vulkan;

void GPUResources::free_pipeline(Pipeline& pipeline) {
    m_device.destroy_pipeline(pipeline);
}

void GPUResources::free_image(Image& image) { m_device.destroy_image(image); }

void GPUResources::free_buffer(UnmanagedBuffer& buffer) {
    m_device.destroy_buffer(buffer);
}

void GPUResources::free_sampler(Sampler& sampler) {
    m_device.destroy_sampler(sampler);
}

void GPUResources::free_descriptor_set(DescriptorSet& set) {
    m_device.destroy_descriptor_set(set);
}

void GPUResources::free_depth_attachment(DepthAttachment& attachment) {
    m_device.destroy_image(attachment.image);
}

void GPUResources::free_colour_attachment(ColourAttachment& attachment) {
    m_device.destroy_image(attachment.image);
}
