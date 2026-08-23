#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/pipeline/graphics_pipeline.hpp"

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

void GPUResources::free_depth_attachment(DepthAttachment& attachment) {
    free_image(attachment.image);
}

void GPUResources::free_colour_attachment(ColourAttachment& attachment) {
    free_image(attachment.image);
}

void GPUResources::free_graphics_pipeline(GraphicsPipeline& pipeline) {
    free_pipeline(pipeline.pipeline);
    m_device.destroy_descriptor_set(pipeline.descriptor_set);
    m_device.destroy_descriptor_set_layout(pipeline.descriptor_set_layout);
}
