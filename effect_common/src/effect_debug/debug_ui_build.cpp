#include "effect_common/debug/debug_ui.hpp"
#include "imgui_impl_vulkan.h"

using namespace effect::renderer;

DebugUI DebugUI::build(const DebugUIDesc& desc) {
    std::array<vk::DescriptorPoolSize, 1> pool_sizes = {
        vk::DescriptorPoolSize{}.setDescriptorCount(1024).setType(
            vk::DescriptorType::eCombinedImageSampler),
    };
    auto pool_info =
        vk::DescriptorPoolCreateInfo{}
            .setPoolSizes(pool_sizes)
            .setMaxSets(1024)
            .setFlags(vk::DescriptorPoolCreateFlagBits::eFreeDescriptorSet);
    auto descriptor_pool = desc.device.createDescriptorPool(pool_info);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    auto& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    ImGui_ImplSDL3_InitForVulkan(desc.window);

    std::array<vk::Format, 1> formats = {desc.target_format};
    auto pipeline_rendering_info =
        vk::PipelineRenderingCreateInfo{}
            .setColorAttachmentCount(1)
            .setColorAttachmentFormats(formats)
            .setDepthAttachmentFormat(desc.depth_format);
    auto init_info = ImGui_ImplVulkan_InitInfo{};
    init_info.PipelineRenderingCreateInfo = pipeline_rendering_info;
    init_info.Instance = desc.instance;
    init_info.PhysicalDevice = desc.physical_device;
    init_info.Device = desc.device;
    init_info.QueueFamily = desc.queue_family;
    init_info.Queue = desc.queue;
    init_info.DescriptorPool = descriptor_pool;
    init_info.ImageCount = 1024;
    init_info.MinImageCount = 2;
    init_info.MSAASamples = VK_SAMPLE_COUNT_1_BIT;
    init_info.UseDynamicRendering = true;
    ImGui_ImplVulkan_Init(&init_info);
    return descriptor_pool;
}
