#include "imgui_handler.h"
#include "SDL3/SDL_video.h"
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_vulkan.h"
#include "util.h"
#include "vulkan_handles.h"
#include <array>
#include <iterator>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_structs.hpp>

#define SDL_ENABLE_OLD_NAMES

namespace effect {
ImGuiHandler ImGuiHandler::init(const VulkanHandles &handles,
                                const VulkanSwapchain &swapchain,
                                const QueueData &graphics_queue,
                                SDL_Window *window) {
    vk::DescriptorPoolSize pool_sizes[] = {
        {vk::DescriptorType::eSampler, 1000},
        {vk::DescriptorType::eCombinedImageSampler, 1000},
        {vk::DescriptorType::eSampledImage, 1000},
        {vk::DescriptorType::eStorageImage, 1000},
        {vk::DescriptorType::eUniformTexelBuffer, 1000},
        {vk::DescriptorType::eStorageTexelBuffer, 1000},
        {vk::DescriptorType::eUniformBuffer, 1000},
        {vk::DescriptorType::eStorageImage, 1000},
        {vk::DescriptorType::eUniformBufferDynamic, 1000},
        {vk::DescriptorType::eStorageBufferDynamic, 1000},
        {vk::DescriptorType::eInputAttachment, 1000}};

    auto pool_info =
        vk::DescriptorPoolCreateInfo{}
            .setFlags(vk::DescriptorPoolCreateFlagBits::eFreeDescriptorSet)
            .setMaxSets(1000)
            .setPoolSizeCount(std::size(pool_sizes))
            .setPoolSizes(pool_sizes);
    vk::DescriptorPool imgui_pool{};
    util::check_error(
        handles.device.createDescriptorPool(&pool_info, nullptr, &imgui_pool),
        "ImGuiHandler::init");

    ImGui::CreateContext();
    ImGui_ImplSDL3_InitForVulkan(window);
    ImGui_ImplVulkan_InitInfo init_info{};
    init_info.Instance = handles.instance;
    init_info.PhysicalDevice = handles.physical_device;
    init_info.Device = handles.device;
    init_info.Queue = graphics_queue.queue;
    init_info.DescriptorPool = imgui_pool;
    init_info.MinImageCount = 3;
    init_info.ImageCount = 3;
    init_info.UseDynamicRendering = true;
    init_info.PipelineRenderingCreateInfo =
        vk::PipelineRenderingCreateInfo{}
            .setColorAttachmentCount(1)
            .setColorAttachmentFormats(swapchain.image_format);
    init_info.MSAASamples = VK_SAMPLE_COUNT_1_BIT;
    ImGui_ImplVulkan_Init(&init_info);
    ImGui_ImplVulkan_CreateFontsTexture();
    return ImGuiHandler{imgui_pool};
}
} // namespace effect
