#include "effect_vulkan/device/device.h"
#include "effect/descriptors/descriptors.h"
#include "effect/descriptors/input_attachment_descriptor.h"
#include "effect/descriptors/queue_descriptors.h"
#include "effect/descriptors/swapchain_descriptors.h"
#include "effect_vulkan/image/image.h"
#include "effect_vulkan/image/image_builder.h"
#include "effect_vulkan/image/input_attachment_builder.h"
#include "effect_vulkan/pipeline/pipeline_builder.h"
#include "effect_vulkan/queue/queue.h"
#include "effect_vulkan/queue/queue_builder.h"
#include "effect_vulkan/swapchain/swapchain.h"
#include "effect_vulkan/swapchain/swapchain_builder.h"
#include <print>

using namespace effect::api::vulkan;

Swapchain Device::create_swapchain(effect::SwapchainDesc desc, Queue& queue) {
    if (!m_surface.has_value()) {
        std::println("effect::api::vulkan::Device::create_swapchain(): Tried "
                     "to create swapchain without a surface! Aborting");
        std::abort();
    }
    return SwapchainBuilder{}
        .set_desc(desc)
        .set_surface(m_surface.value())
        .build(m_device, m_physical_device, queue.queue());
}

Queue Device::create_queue(effect::QueueDesc desc) {
    return QueueBuilder{}.set_desc(desc).build(m_device, m_vkb_device);
}

Image Device::create_image(ImageDesc desc) {
    return ImageBuilder{}.set_desc(desc).build(m_device, m_allocator);
}

void Device::destroy_swapchain(Swapchain& swapchain) { swapchain.destroy(); }
void Device::destroy_queue(Queue& queue) { queue.destroy(); }

void Device::destroy() {
    m_descriptor_pool.destroy();
    vmaDestroyAllocator(m_allocator);
    m_device.destroy();
}

void Device::destroy_image(Image& image) { image.destroy(); }

Pipeline Device::create_pipeline(GraphicsPipelineDesc desc) {
    switch (desc.pipeline_type) {
    case effect::PipelineType::PostProcess:
        return GraphicsPipelineBuilder{}
            .set_desc(desc)
            .set_descriptor_layouts({m_descriptor_pool.draw_image_set().layout})
            .build(m_device);
    case effect::PipelineType::Draw:
        return GraphicsPipelineBuilder{}.set_desc(desc).build(m_device);
    }
}

void Device::destroy_pipeline(Pipeline& pipeline) { pipeline.destroy(); }

InputAttachment Device::create_input_attachment(Image image,
                                                InputAttachmentDesc desc) {
    vk::DescriptorSet attachment_set;
    switch (desc.type) {
    case effect::InputAttachmentType::Colour:
        attachment_set = m_descriptor_pool.draw_image_set().set;
        break;
    case effect::InputAttachmentType::Depth:
        std::println("Depth Input attachment unimplemented");
        std::abort();
        break;
    }
    return InputAttachmentBuilder{image}
        .set_set(attachment_set)
        .build(m_device);
}
