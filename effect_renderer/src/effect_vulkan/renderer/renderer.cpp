#include "effect_renderer/renderer/renderer.hpp"
#include "effect_renderer/rendergraph/rendergraph.hpp"
#include "effect_vulkan/synchronisation/barriers.hpp"

using namespace effect::renderer;
using namespace effect::renderer::vulkan;

void Renderer::begin_frame() {
    m_frame_indices.frame_number += 1;
    m_frame_indices.frame_in_flight =
        m_frame_indices.frame_number % FRAMES_IN_FLIGHT;
    auto& current_frame = m_frames[m_frame_indices.frame_in_flight];
    current_frame.wait_and_reset(*m_device);
    auto cmd = current_frame.command_buffer();
    auto begin_info = vk::CommandBufferBeginInfo{}.setFlags(
        vk::CommandBufferUsageFlagBits::eOneTimeSubmit);
    cmd.begin(begin_info);

    m_transfer_queue->begin_frame(m_frame_indices.frame_in_flight);

    if (m_resize_needed) {
        m_resize();
        m_resize_needed = false;
    }
    m_swapchain.next_image(*m_device, current_frame,
                           m_frame_indices.frame_in_flight);
}

void Renderer::end_frame() {
    auto& current_frame = m_frames[m_frame_indices.frame_in_flight];
    auto cmd = current_frame.command_buffer();

    cmd.end();
    m_queue.submit(*m_device, current_frame, m_transfer_queue.get());
    m_swapchain.present(m_queue, *m_device);
}

void Renderer::execute_render_graph(RenderGraph& graph) {
    auto& current_frame = m_frames[m_frame_indices.frame_in_flight];
    graph.execute(current_frame.command_buffer(), *m_gpu_resources,
                  current_frame.swapchain_image,
                  current_frame.swapchain_image_view, m_swapchain.extent());

    if (graph.writes_swapchain()) {
        insert_image_barrier(current_frame.command_buffer(),
                             BarrierType::eSwapchainDrawToPresent,
                             current_frame.swapchain_image);
    } else {
        insert_image_barrier(current_frame.command_buffer(),
                             BarrierType::eSwapchainUndefinedToPresent,
                             current_frame.swapchain_image);
    }
}

void Renderer::resize(uint32_t width, uint32_t height) {
    m_resize_needed = true;
    m_new_size.width = width;
    m_new_size.height = height;
}

void Renderer::m_resize() {
    m_device->device().waitIdle();
    m_swapchain.resize_swapchain(*m_device, m_new_size);
    m_gpu_resources->set_swapchain_info(
        {.extent = m_swapchain.extent(), .format = m_swapchain.format()});
}

void Renderer::wait_idle() {
    m_device->wait_idle();
    m_queue.idle();
}

Renderer::~Renderer() {
    m_device->wait_idle();
    for (auto& frame : m_frames) {
        frame.destroy(*m_device);
    }
    m_gpu_resources->destroy();
    m_swapchain.destroy(*m_device, m_instance);
    m_transfer_queue->destroy(*m_device);
    m_queue.destroy(*m_device);
    m_device->destroy();
    m_instance.destroy();
}
