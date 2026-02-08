#include "effect_renderer/renderer/renderer.hpp"
#include "glm/ext/matrix_clip_space.hpp"

using namespace effect::api::vulkan;

effect::renderer::Renderer
effect::renderer::Renderer::build(const RendererDesc& desc,
                                  Instance&& instance) {
    static_assert(FRAMES_IN_FLIGHT > 0);
    auto window_dimensions =
        vk::Extent2D{desc.window_width, desc.window_height};

    auto device = Device::build(DeviceDesc{
        .surface = desc.surface, .instance = instance.vkb_instance()});

    auto queue = Queue::build(QueueDesc{.device = device});

    auto swapchain =
        Swapchain::build(SwapchainDesc{.device = device,
                                       .surface = desc.surface,
                                       .extent = window_dimensions,
                                       .format = vk::Format::eB8G8R8A8Srgb,
                                       .present_mode = desc.present_mode});
    std::vector<Frame> frames{};
    for (uint64_t i = 0; i < FRAMES_IN_FLIGHT; ++i) {
        frames.emplace_back(Frame::build({.device = device, .queue = queue}));
    }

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
    auto projection_matrix = glm::perspective(
        glm::radians(60.0f),
        static_cast<float>(window_dimensions.width) / window_dimensions.height,
        10000.0f, 0.1f);

    glm::mat4 view_matrix =
        glm::lookAtLH(glm::vec3{0.0f, 0.0f, -10.0f},
                      glm::vec3{0.0f, 0.0f, 1.0f}, glm::vec3{0.0f, 1.0f, 0.0f});

    auto uniform_data = effect::renderer::UniformData{};
    uniform_data.projection_matrix = projection_matrix;
    uniform_data.view_matrix = view_matrix;

    // TODO: Problem here, move happens before transfer does!
    scene_data.update_uniforms(device, transfer_queue.get(), data_writer,
                               uniform_data, 0);
    transfer_queue->wait_idle(device);

    return {std::move(device),
            std::move(queue),
            std::move(swapchain),
            std::move(depth_image),
            std::move(frames),
            std::move(post_process_pipeline),
            std::move(post_process_pool),
            post_process_set,
            std::move(data_writer),
            std::move(instance),
            std::move(scene_data),
            std::move(transfer_queue)};
}
