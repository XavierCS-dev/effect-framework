#include "effect_common/debug/logger.hpp"
#include "effect_vulkan/image/image.h"
#include "effect_vulkan/image/image_builder.h"
#include "effect_vulkan/queue/queue.h"
#include "effect_vulkan/texture/texture.h"
#include "effect_vulkan/texture/texture_builder.h"
#include "effect_vulkan/transfer/data_writer.h"
#include "vulkan/vulkan.hpp"
#include <algorithm>
#include <cmath>

using namespace effect::api::vulkan;

void generate_mip_levels(const Device& device, const Queue& queue,
                         DataWriter& writer, Image& image,
                         const effect::renderer::ImageData* image_data,
                         int32_t required_mip_levels) {
    auto write_info =
        ImageWriteInfo{.src_layout = vk::ImageLayout::eUndefined,
                       .dst_layout = vk::ImageLayout::eTransferSrcOptimal,
                       .target_level = 0};
    writer.write_image_packed(device, image, *image_data, queue, write_info);

    auto blit_info =
        ImageBlitInfo{.src_layout = vk::ImageLayout::eTransferSrcOptimal,
                      .dst_old_layout = vk::ImageLayout::eUndefined,
                      .dst_new_layout = vk::ImageLayout::eTransferSrcOptimal,
                      .src_level = 0,
                      .dst_level = 1,
                      .filter = vk::Filter::eLinear,
                      .src_offset = {},
                      .dst_offset = {}};
    for (auto i = 1; i < required_mip_levels; ++i) {
        blit_info.src_level = i - 1;
        blit_info.dst_level = i;
        blit_info.src_offset.x = image.extent().width >> (i - 1);
        blit_info.src_offset.y = image.extent().height >> (i - 1);
        blit_info.src_offset.z = 1;
        blit_info.dst_offset.x = image.extent().width >> i;
        blit_info.dst_offset.y = image.extent().height >> i;
        blit_info.dst_offset.z = 1;
        writer.blit_image(device, queue, image, image, blit_info);
    }

    queue.instant_submit(device, [&](vk::CommandBuffer cmd) {
        auto image_barrier =
            vk::ImageMemoryBarrier2{}
                .setSrcStageMask({})
                .setSrcAccessMask({})
                .setDstStageMask({})
                .setDstAccessMask({})
                .setOldLayout(vk::ImageLayout::eTransferSrcOptimal)
                .setNewLayout(vk::ImageLayout::eShaderReadOnlyOptimal)
                .setSrcQueueFamilyIndex(vk::QueueFamilyIgnored)
                .setDstQueueFamilyIndex(vk::QueueFamilyIgnored)
                .setImage(image.image())
                .setSubresourceRange(image.subresource_range());

        auto depency_info =
            vk::DependencyInfo{}.setImageMemoryBarriers(image_barrier);

        cmd.pipelineBarrier2(depency_info);
    });
}

Texture TextureBuilder::build(const Device& device, const Queue& queue,
                              DataWriter& writer) {
    if (image_data == nullptr) {
        effect::log_err("Failed to create texture, missing image data",
                        std::source_location::current(), true);
    }
    auto required_mip_levels =
        std::floor(std::log2(std::max(image_data->width, image_data->height))) +
        1;
    auto standard_usages = vk::ImageUsageFlagBits::eTransferDst |
                           vk::ImageUsageFlagBits ::eSampled;
    auto image_usage =
        image_data->requires_mip_levels
            ? standard_usages | vk::ImageUsageFlagBits::eTransferSrc
            : standard_usages;
    auto image =
        ImageBuilder{}
            .set_aspect_mask(vk::ImageAspectFlagBits::eColor)
            .set_format(format)
            .set_mip_levels(image_data->requires_mip_levels
                                ? required_mip_levels
                                : 1) // TODO: Change 1 to built in mip levels
            .set_memory_usage(VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE)
            .set_usages(image_usage)
            .set_extent({extent.width, extent.height, 1})
            .build(device);

    if (image_data->requires_mip_levels) {
        generate_mip_levels(device, queue, writer, image, image_data,
                            required_mip_levels);
    } else {
        auto write_info = ImageWriteInfo{
            .src_layout = vk::ImageLayout::eUndefined,
            .dst_layout = vk::ImageLayout::eShaderReadOnlyOptimal,
            .target_level = 0};
        writer.write_image_packed(device, image, *image_data, queue,
                                  write_info);
    }

    auto texture = Texture{sampler, std::move(image)};
    // Doesn't work if not a texture... but we need to pass images

    return texture;
}
