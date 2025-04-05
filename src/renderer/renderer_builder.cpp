#include "renderer_builder.h"
#include "buffer_builder.h"
#include "buffer_writer.h"
#include "buffer_writer_builder.h"
#include "command_pool_builder.h"
#include "graphics_pipeline_builder.h"
#include "image.h"
#include "image_builder.h"
#include "image_descriptors.h"
#include "image_writer.h"
#include "pipeline.h"
#include "pipeline_builder.h"
#include "pipeline_descriptors.h"
#include "push_constants.h"
#include "renderer_descriptors.h"
#include "swapchain_builder.h"
#include "vertex.h"
#include "vulkan_handles.h"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <print>
#include <vulkan/vulkan_enums.hpp>

using namespace effect;

vk::Instance RendererBuilder::init_instance() {
    auto features12 = vk::PhysicalDeviceVulkan12Features{}
                          .setTimelineSemaphore(true)
                          .setBufferDeviceAddress(true);
    auto features13 = vk::PhysicalDeviceVulkan13Features{}
                          .setSynchronization2(true)
                          .setDynamicRendering(true);
    this->m_instance = effect::InstanceBuilder{}
                           .set_vulkan_12_features(features12)
                           .set_vulkan_13_features(features13)
                           .set_api_version({1, 3, 0})
                           .set_app_name(this->app_name)
                           .set_validation_layers(false)
#ifndef NDEBUG
                           .set_validation_layers(true)
#endif
                           .build();
    this->m_instance_initialised = true;
    return this->m_instance.value().instance;
}

void RendererBuilder::init_handles() {
    if (this->surface == nullptr) {
        std::println("RendererBuilder::init_handles(): SurfaceKHR is nullptr!");
        std::abort();
    }
    this->m_handles = VulkanHandlesBuilder{}
                          .set_instance(this->m_instance.value())
                          .set_surface(this->surface)
                          .build();
}

void RendererBuilder::init_command_pool() {
    this->m_command_pool = CommandPoolBuilder{}.build(this->m_handles.value());
}

void RendererBuilder::init_swapchain() {
    vk::PresentModeKHR mode;
    switch (this->present_mode) {
    case VSYNC:
        mode = vk::PresentModeKHR::eFifo;
        break;
    case UNLOCKED:
        mode = vk::PresentModeKHR::eMailbox;
        break;
    default:
        mode = vk::PresentModeKHR::eMailbox;
        break;
    };

    this->m_swapchain = SwapchainBuilder{}
                            .set_hdr(false)
                            .set_present_mode(mode)
                            .set_window_dimensions({this->window_dimensions[0],
                                                    this->window_dimensions[1]})
                            .build(this->m_handles.value());
}

void RendererBuilder::init_allocator() {
    auto allocator_info = VmaAllocatorCreateInfo{};

    allocator_info.device = this->m_handles.value().device;
    allocator_info.physicalDevice = this->m_handles.value().physical_device;
    allocator_info.instance = this->m_handles.value().instance.instance;
    allocator_info.flags = VMA_ALLOCATOR_CREATE_BUFFER_DEVICE_ADDRESS_BIT;
    /*
    allocator_info.flags = VmaAllocatorCreateFlagBits::
        VMA_ALLOCATOR_CREATE_KHR_DEDICATED_ALLOCATION_BIT;
        */
    vmaCreateAllocator(&allocator_info, &this->m_allocator);
}

void RendererBuilder::init_draw_image() {
    this->m_draw_image =
        effect::ImageBuilder{}
            .set_access_flags(vk::AccessFlagBits2::eColorAttachmentRead |
                              vk::AccessFlagBits2::eColorAttachmentWrite)
            .set_stage_flags(vk::PipelineStageFlagBits2::eColorAttachmentOutput)
            .set_usage_flags(vk::ImageUsageFlagBits::eTransferSrc |
                             vk::ImageUsageFlagBits::eColorAttachment |
                             vk::ImageUsageFlagBits::eTransferDst)
            .set_extent(
                {this->render_dimensions[0], this->render_dimensions[1], 1})
            .set_sample_flags(vk::SampleCountFlagBits::e1)
            .set_queue_family_index(
                this->m_handles.value().graphics_queue.queue_family)
            .build(this->m_handles.value(), this->m_allocator);
    auto transition_info =
        effect::ImageTransitionDescriptor{}
            .set_dst_access(vk::AccessFlagBits2::eColorAttachmentWrite)
            .set_dst_aspect(vk::ImageAspectFlagBits::eColor)
            .set_dst_layout(vk::ImageLayout::eAttachmentOptimal)
            .set_dst_queue_family(
                this->m_handles.value().graphics_queue.queue_family)
            .set_dst_stage(vk::PipelineStageFlagBits2::eColorAttachmentOutput)
            .set_src(this->m_draw_image.value());
    effect::ImageWriter::transition_image(transition_info,
                                          this->m_command_pool.value());
}

void RendererBuilder::init_graphics_pipeline() {
    auto vertex_module = ShaderModuleBuilder{}
                             .set_code_path("vertex.spv")
                             .build(this->m_handles.value().device);
    auto fragment_module = ShaderModuleBuilder{}
                               .set_code_path("fragment.spv")
                               .build(this->m_handles.value().device);
    auto vertex_stage = vk::PipelineShaderStageCreateInfo{}
                            .setModule(vertex_module)
                            .setStage(vk::ShaderStageFlagBits::eVertex)
                            .setPName("main");
    auto fragment_stage = vk::PipelineShaderStageCreateInfo{}
                              .setModule(fragment_module)
                              .setStage(vk::ShaderStageFlagBits::eFragment)
                              .setPName("main");
    auto push_constants = vk::PushConstantRange{}
                              .setOffset(0)
                              .setStageFlags(vk::ShaderStageFlagBits::eVertex)
                              .setSize(sizeof(PushConstants));
    auto layout = PipelineLayoutBuilder{}
                      .set_layouts({})
                      .set_flags({})
                      .set_push_constant_ranges({push_constants})
                      .build(this->m_handles.value().device);
    this->m_pipeline =
        GraphicsPipelineBuilder{}
            .set_pipeline_layout(layout)
            .set_depth_attachment_format(vk::Format::eUndefined)
            .set_colour_attachment_format(this->m_draw_image.value().format())
            .add_shader_stage(vertex_stage)
            .add_shader_stage(fragment_stage)
            .build(this->m_handles.value());
    this->m_handles.value().device.destroyShaderModule(vertex_module);
    this->m_handles.value().device.destroyShaderModule(fragment_module);
}

Renderer RendererBuilder::build() {
    if (!this->m_instance_initialised) {
        std::println("RendererBuilder::build(): init_instance() must be called "
                     "before build()! You need it to create a SurfaceKHR");
        std::abort();
    }

    init_handles();
    init_command_pool();
    init_swapchain();
    init_allocator();
    init_draw_image();
    init_graphics_pipeline();

    std::array<Vertex, 4> rect_vertices;

    rect_vertices[0].position = {0.5, -0.5, 0.0};
    rect_vertices[1].position = {0.5, 0.5, 0.0};
    rect_vertices[2].position = {-0.5, -0.5, 0.0};
    rect_vertices[3].position = {-0.5, 0.5, 0.0};

    rect_vertices[0].colour = {0, 0, 0, 1};
    rect_vertices[1].colour = {0.5, 0.5, 0.5, 1};
    rect_vertices[2].colour = {1, 0, 0, 1};
    rect_vertices[3].colour = {0, 1, 0, 1};

    std::array<uint32_t, 6> rect_indices;

    rect_indices[0] = 0;
    rect_indices[1] = 2;
    rect_indices[2] = 1;

    rect_indices[3] = 2;
    rect_indices[4] = 3;
    rect_indices[5] = 1;

    std::array<uint32_t, 1> queue_family = {
        this->m_handles.value().graphics_queue.queue_family};
    auto vertex_buffer =
        BufferBuilder{}
            .set_allocation_flags(
                VmaAllocationCreateFlagBits::VMA_ALLOCATION_CREATE_MAPPED_BIT |
                VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT)
            .set_property_flags(vk::MemoryPropertyFlagBits::eDeviceLocal |
                                vk::MemoryPropertyFlagBits::eHostVisible)
            .set_memory_usage(
                VmaMemoryUsage::VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE)
            .set_usage_flags(vk::BufferUsageFlagBits::eVertexBuffer |
                             vk::BufferUsageFlagBits::eShaderDeviceAddress)
            .set_size(sizeof(rect_vertices))
            .set_queue_family_indices(queue_family)
            .build(this->m_allocator);
    auto index_buffer =
        BufferBuilder{}
            .set_allocation_flags(
                VmaAllocationCreateFlagBits::VMA_ALLOCATION_CREATE_MAPPED_BIT |
                VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT)
            .set_property_flags(vk::MemoryPropertyFlagBits::eDeviceLocal |
                                vk::MemoryPropertyFlagBits::eHostVisible)
            .set_memory_usage(
                VmaMemoryUsage::VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE)
            .set_usage_flags(vk::BufferUsageFlagBits::eIndexBuffer |
                             vk::BufferUsageFlagBits::eShaderDeviceAddress)
            .set_size(sizeof(rect_indices))
            .set_queue_family_indices(queue_family)
            .build(this->m_allocator);
    auto address = m_handles.value().device.getBufferAddress(
        vk::BufferDeviceAddressInfo{}.setBuffer(vertex_buffer.buffer()));

    auto buffer_writer =
        BufferWriterBuilder{}.build(this->m_handles.value(), this->m_allocator);
    auto vertex_write = BufferWriteDescriptor{vertex_buffer}
                            .set_data(rect_vertices.data())
                            .set_buffer_offset(0)
                            .set_size(sizeof(rect_vertices));
    auto index_write = BufferWriteDescriptor{index_buffer}
                           .set_data(rect_indices.data())
                           .set_buffer_offset(0)
                           .set_size(sizeof(rect_indices));
    buffer_writer.write_data(vertex_write, this->m_allocator,
                             this->m_handles.value());
    buffer_writer.write_data(index_write, this->m_allocator,
                             this->m_handles.value());

    return Renderer{this->m_handles.value(),
                    this->m_command_pool.value(),
                    this->m_swapchain.value(),
                    this->m_allocator,
                    this->m_draw_image.value(),
                    this->m_pipeline.value(),
                    vertex_buffer,
                    index_buffer,
                    address,
                    buffer_writer};
}
