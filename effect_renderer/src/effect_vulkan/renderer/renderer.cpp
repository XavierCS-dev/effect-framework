#include "effect_renderer/renderer/renderer.hpp"
#include "effect_renderer/rendergraph/rendergraph.hpp"
#include "effect_vulkan/swapchain/swapchain.hpp"
#include "effect_vulkan/synchronisation/barriers.hpp"
#include "vulkan/vulkan.hpp"
#include <imgui_impl_vulkan.h>
#include <vulkan/vulkan_core.h>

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

    if (m_swapchain_update_needed) {
        m_update_swapchain();
    }
    m_gpu_resources->execute_deferred_operations();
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

std::unique_ptr<RenderGraph> Renderer::create_render_graph() {
    return RenderGraph::build(*m_device, *m_gpu_resources);
}

void Renderer::execute_render_graph(RenderGraph& graph) {
    auto& current_frame = m_frames[m_frame_indices.frame_in_flight];
    graph.execute(current_frame.command_buffer(), current_frame.swapchain_image,
                  current_frame.swapchain_image_view, m_swapchain.extent());

    insert_image_barrier_custom(
        current_frame.command_buffer(), current_frame.swapchain_image,
        ImageBarrierDesc{.src_usage = graph.latest_swapchain_usage(),
                         .dst_usage = Swapchain::present_usage(),
                         .subresource_range = Swapchain::subresource_range(),
                         .dependency_flags =
                             vk::DependencyFlagBits::eByRegion});
}

void Renderer::update_swapchain(uint32_t width, uint32_t height) {
    m_swapchain_update_needed = true;
    m_new_swapchain_info.extent.width = width;
    m_new_swapchain_info.extent.height = height;
}

void Renderer::m_update_swapchain() {
    m_device->device().waitIdle();
    m_swapchain.resize_swapchain(*m_device, m_new_swapchain_info.extent);
    m_swapchain_update_needed = false;
}

void Renderer::wait_idle() {
    m_device->wait_idle();
    m_queue.idle();
    m_transfer_queue->wait_idle(*m_device);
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

void Renderer::init_imgui_vulkan() {
    ImGui_ImplVulkan_InitInfo init_info{};
    init_info.Instance = m_instance.instance();
    init_info.ApiVersion = VK_API_VERSION_1_4;
    init_info.UseDynamicRendering = true;
    init_info.PhysicalDevice = m_device->physical_device();
    init_info.Device = m_device->device();
    init_info.QueueFamily = m_queue.queue_family();
    init_info.Queue = m_queue.queue();
    init_info.MinImageCount = 2;
    init_info.ImageCount = 2;
    init_info.Allocator = nullptr;
    init_info.PipelineCache = nullptr;
    init_info.DescriptorPoolSize =
        IMGUI_IMPL_VULKAN_MINIMUM_SAMPLED_IMAGE_POOL_SIZE;
    VkFormat colour_attachment_format =
        static_cast<VkFormat>(m_swapchain.format());
    init_info.PipelineInfoMain.PipelineRenderingCreateInfo =
        VkPipelineRenderingCreateInfo{
            .sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO,
            .pNext = nullptr,
            .viewMask = 0,
            .colorAttachmentCount = 1,
            .pColorAttachmentFormats = &colour_attachment_format,
            .depthAttachmentFormat = {},
            .stencilAttachmentFormat = {},
        };
    ImGui_ImplVulkan_Init(&init_info);
}
