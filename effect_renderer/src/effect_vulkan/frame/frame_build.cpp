#include "effect_renderer/primitives/render_instance_data.hpp"
#include "effect_renderer/primitives/uniform_data.hpp"
#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/buffers/buffer_build.hpp"
#include "effect_vulkan/common.hpp"
#include "effect_vulkan/frame/frame.hpp"
#include "effect_vulkan/queue/queue.hpp"

using namespace effect::renderer::vulkan;

Frame Frame::build(const FrameDesc& desc) {
    auto vk_device = desc.device.device();
    auto pool_info = vk::CommandPoolCreateInfo{}.setQueueFamilyIndex(
        desc.queue.queue_family());
    auto pool = vk_device.createCommandPool(pool_info);
    auto cmd_info = vk::CommandBufferAllocateInfo{}
                        .setCommandBufferCount(1)
                        .setCommandPool(pool)
                        .setLevel(vk::CommandBufferLevel::ePrimary);
    vk::CommandBuffer cmd_buffer =
        vk_device.allocateCommandBuffers(cmd_info).front();
    auto semapore_type_info =
        vk::SemaphoreTypeCreateInfo{}
            .setSemaphoreType(vk::SemaphoreType::eTimeline)
            .setInitialValue(0);
    auto semaphore_info =
        vk::SemaphoreCreateInfo{}.setPNext(&semapore_type_info);
    auto timeline_semaphore = vk_device.createSemaphore(semaphore_info);
    auto instance_buffer_desc = BufferDesc{
        .device = desc.device, .initial_size = 1, .type = BufferType::eGeneral};
    auto instance_buffer =
        Buffer<renderer::RenderInstanceData>::build_unmanaged(
            instance_buffer_desc);

    auto uniform_buffer_desc = BufferDesc{
        .device = desc.device, .initial_size = 1, .type = BufferType::eGeneral};
    auto uniform_buffer =
        Buffer<renderer::UniformData>::build_unmanaged(uniform_buffer_desc);
    return Frame{pool, cmd_buffer, timeline_semaphore,
                 std::move(instance_buffer), std::move(uniform_buffer)};
}
