#include "effect_renderer/renderer/instance.hpp"
#include "effect_renderer/renderer/vulkan_renderer2d.hpp"
#include "effect_vulkan/constants.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/frame/frame.hpp"
#include "effect_vulkan/queue/queue.hpp"
#include "effect_vulkan/swapchain/swapchain.hpp"
#include "vulkan/vulkan.hpp"

using namespace effect::renderer::vulkan;

Renderer2D Renderer2D::build(Renderer2DDesc desc) {
    auto instance =
        Instance::build({.app_name = desc.app_name, .debug = desc.debug});
    auto device = Device::build(
        {.surface = desc.surface, .instance = instance.vkb_instance()});

    auto swapchain = Swapchain::build({
        .device = device,
        .surface = desc.surface,
        .extent = {desc.window_width, desc.window_height},
        .format = vk::Format::eR8G8B8A8Srgb,
        .present_mode = desc.present_mode,
    });

    auto queue = Queue::build({.device = device});

    std::vector<Frame> frames{};
    for (uint32_t i = 0; i < FRAMES_IN_FLIGHT; ++i) {
        frames.emplace_back(Frame::build({.device = device, .queue = queue}));
    }

    // TODO: Figure out how much of the below I actually need, eg, do I really
    // need data writer, do I want to get rid of scene data and replace with
    // simpler alternatives? For now I think I will do the bare minimum,
    // blitting a colour to a swapchain image..so..what do I need for that?
    // Build up from there.

    auto depth_image = DepthImage::build(
        DepthImageDesc{.device = device, .extent = window_dimensions});

    auto post_process_pool = DescriptorPool::build(DescriptorPoolDesc{
        .device = device,
        .sizes = {vk::DescriptorPoolSize{}.setDescriptorCount(1).setType(
            vk::DescriptorType::eInputAttachment)}});

    auto post_process_bindings =
        vk::DescriptorSetLayoutBinding{}
            .setBinding(0)
            .setDescriptorCount(1)
            .setDescriptorType(vk::DescriptorType::eInputAttachment)
            .setStageFlags(vk::ShaderStageFlagBits::eFragment);
    auto post_process_layout_info =
        vk::DescriptorSetLayoutCreateInfo{}.setBindings(post_process_bindings);
    auto post_process_set = DescriptorSet::build(DescriptorSetDesc{
        .device = device, .layout_info = post_process_layout_info});
    post_process_pool.allocate_descriptor_set(device, post_process_set);

    auto post_process_pipeline = Pipeline::build(PipelineDesc{
        .device = device,
        .type = PipelineType::ePostProcess,
        .out_attachment_format = swapchain.format(),
        .shaders = {ShaderStage{.stage = vk::ShaderStageFlagBits::eVertex,
                                .path = "post_process.spv",
                                .entry_point = "vertMain"},
                    ShaderStage{.stage = vk::ShaderStageFlagBits::eFragment,
                                .path = "post_process.spv",
                                .entry_point = "fragMain"}},
        .layouts = {post_process_set.layout}});

    auto data_writer = DataWriter::build(DataWriterDesc{.device = device});

    auto transfer_queue = TransferQueue::build(
        TransferQueueDesc{.device = device, .queue = queue});
    transfer_queue->init();
    auto scene_data = SceneData::build(SceneDataDesc{
        .device = device,
        .target_extent = {window_dimensions.width, window_dimensions.height},
        .target_format = vk::Format::eR8G8B8A8Srgb});

    post_process_pool.write_image_descriptor_set(
        device, post_process_set, vk::ImageLayout::eRenderingLocalRead,
        vk::DescriptorType::eInputAttachment,
        scene_data.target_image().image_view(),
        scene_data.target_image().sampler());
    transfer_queue->wait_idle(device);
}
