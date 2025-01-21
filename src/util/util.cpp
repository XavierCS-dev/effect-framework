#include "util.h"
#include "VkBootstrap.h"
#include "vk_init.h"
#include "vulkan/vulkan.hpp"
#include <cstdio>
#include <cstdlib>
#include <expected>
#include <filesystem>
#include <fstream>
#include <ios>
#include <ostream>
#include <print>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>
#include <vulkan/vulkan_to_string.hpp>

namespace effect {

namespace util {
void transition_image(vk::CommandBuffer command_buffer, vk::Image image,
                      vk::ImageLayout old_layout, vk::ImageLayout new_layout) {
    auto aspect_mask = (new_layout == vk::ImageLayout::eDepthAttachmentOptimal)
                           ? vk::ImageAspectFlagBits::eDepth
                           : vk::ImageAspectFlagBits::eColor;

    auto subresource_range = init::image_subresource_range(aspect_mask);
    auto image_barrier =
        vk::ImageMemoryBarrier2{}
            .setSrcStageMask(vk::PipelineStageFlagBits2::eAllCommands)
            .setSrcAccessMask(vk::AccessFlagBits2::eMemoryWrite)
            .setDstStageMask(vk::PipelineStageFlagBits2::eAllCommands)
            .setDstAccessMask(vk::AccessFlagBits2::eMemoryWrite |
                              vk::AccessFlagBits2::eMemoryRead)
            .setOldLayout(old_layout)
            .setNewLayout(new_layout)
            .setSubresourceRange(subresource_range)
            .setImage(image);
    auto dep_info = vk::DependencyInfo{}
                        .setImageMemoryBarrierCount(1)
                        .setImageMemoryBarriers(image_barrier);
    command_buffer.pipelineBarrier2(&dep_info);
}

void copy_image_to_image(vk::CommandBuffer command_buffer, vk::Image src,
                         PhysicalSize src_size, vk::Image dst,
                         PhysicalSize dst_size) {
    auto src_subresource = vk::ImageSubresourceLayers{}
                               .setAspectMask(vk::ImageAspectFlagBits::eColor)
                               .setBaseArrayLayer(0)
                               .setLayerCount(1)
                               .setMipLevel(0);
    auto dst_subresource = vk::ImageSubresourceLayers{}
                               .setAspectMask(vk::ImageAspectFlagBits::eColor)
                               .setBaseArrayLayer(0)
                               .setLayerCount(1)
                               .setMipLevel(0);
    ;
    auto blit_region =
        vk::ImageBlit2{}
            .setSrcSubresource(src_subresource)
            .setDstSubresource(dst_subresource)
            .setSrcOffsets({vk::Offset3D{}.setX(0).setY(0).setZ(0),
                            {vk::Offset3D{}
                                 .setX(src_size.width)
                                 .setY(src_size.height)
                                 .setZ(1)}})
            .setDstOffsets({vk::Offset3D{}.setX(0).setY(0).setZ(0),
                            {vk::Offset3D{}
                                 .setX(dst_size.width)
                                 .setY(dst_size.height)
                                 .setZ(1)}});

    auto blit_info =
        vk::BlitImageInfo2{}
            .setDstImage(dst)
            .setSrcImage(src)
            .setDstImageLayout(vk::ImageLayout::eTransferDstOptimal)
            .setSrcImageLayout(vk::ImageLayout::eTransferSrcOptimal)
            .setFilter(vk::Filter::eLinear)
            .setRegionCount(1)
            .setRegions(blit_region);
    command_buffer.blitImage2(blit_info);
}

void check_error(vk::Result result, std::string message) {
#ifndef NDEBUG
    auto vk_error = vk::to_string(result);
    if (result != vk::Result::eSuccess) {
        std::println("{}: {}", message, vk_error);
    }
#endif
}

void loader_shader_module(std::string file_path, vk::Device device,
                          vk::ShaderModule* out) {
    std::ifstream file(file_path, std::ios::ate | std::ios::binary);
    if (!file) {
        std::println("Missing Shader {}", file_path);
        std::abort();
    }
    auto end = file.tellg();
    file.seekg(0, std::ios::beg);
    auto file_size = end - file.tellg();
    if (file_size <= 0) {
        std::println("{} is empty", file_path);
        std::abort();
    }
    std::vector<uint32_t> buffer(file_size / sizeof(uint32_t));
    file.read(reinterpret_cast<char*>(buffer.data()), file_size);
    file.close();
    auto create_info = vk::ShaderModuleCreateInfo{}
                           .setCodeSize(buffer.size() * sizeof(uint32_t))
                           .setPCode(buffer.data());
    vk::ShaderModule shader_module{};
    util::check_error(
        device.createShaderModule(&create_info, nullptr, &shader_module),
        "util::load_shader_module()");
    *out = shader_module;
}

} // namespace util

} // namespace effect
