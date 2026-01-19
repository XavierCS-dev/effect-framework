#include "effect_renderer/debug/debug_ui.hpp"
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_vulkan.h"
#include "vulkan/vulkan.hpp"
#include <array>
#include <effect_debug/debug_ui_builder.h>
#include <vulkan/vulkan_core.h>

using namespace effect::renderer;

DebugUI DebugUIBuilder::build() {
    std::array<vk::DescriptorPoolSize, 1> pool_sizes = {
        vk::DescriptorPoolSize{}.setDescriptorCount(1024).setType(
            vk::DescriptorType::eCombinedImageSampler),
    };
    auto pool_info =
        vk::DescriptorPoolCreateInfo{}
            .setPoolSizes(pool_sizes)
            .setMaxSets(1024)
            .setFlags(vk::DescriptorPoolCreateFlagBits::eFreeDescriptorSet);
    auto descriptor_pool = device.createDescriptorPool(pool_info);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    auto& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    ImGui_ImplSDL3_InitForVulkan(window);

    std::array<vk::Format, 1> formats = {target_format};
    auto pipeline_rendering_info = vk::PipelineRenderingCreateInfo{}
                                       .setColorAttachmentCount(1)
                                       .setColorAttachmentFormats(formats)
                                       .setDepthAttachmentFormat(depth_format);
    auto init_info = ImGui_ImplVulkan_InitInfo{};
    init_info.PipelineRenderingCreateInfo = pipeline_rendering_info;
    init_info.Instance = instance;
    init_info.PhysicalDevice = physical_device;
    init_info.Device = device;
    init_info.QueueFamily = queue_family;
    init_info.Queue = queue;
    init_info.DescriptorPool = descriptor_pool;
    init_info.ImageCount = 1024;
    init_info.MinImageCount = 2;
    init_info.MSAASamples = VK_SAMPLE_COUNT_1_BIT;
    init_info.UseDynamicRendering = true;
    ImGui_ImplVulkan_Init(&init_info);
    return descriptor_pool;
}
