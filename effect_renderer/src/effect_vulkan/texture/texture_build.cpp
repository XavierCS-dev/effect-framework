#include "effect_vulkan/texture/texture.hpp"
#include "effect_vulkan/transfer/data_writer.hpp"

using namespace effect::renderer::vulkan;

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

Texture Texture::build(const TextureDesc& desc) {
    if (desc.image == nullptr) {
        effect::log_err("Failed to create texture, missing image data",
                        std::source_location::current(), true);
    }
    uint32_t required_mip_levels =
        std::floor(std::log2(std::max(desc.image->width, desc.image->height))) +
        1;
    auto standard_usages = vk::ImageUsageFlagBits::eTransferDst |
                           vk::ImageUsageFlagBits ::eSampled;
    auto image_usage =
        desc.image->requires_mip_levels
            ? standard_usages | vk::ImageUsageFlagBits::eTransferSrc
            : standard_usages;

    auto image = Image::build(ImageDesc{
        .device = desc.device,
        .memory_usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE,
        .mip_levels = desc.image->requires_mip_levels ? required_mip_levels : 1,
        .aspect_mask = vk::ImageAspectFlagBits::eColor,
        .usages = image_usage,
        .format = desc.format,
        .extent = {desc.extent.width, desc.extent.height, 1}});

    if (desc.image->requires_mip_levels) {
        generate_mip_levels(desc.device, desc.queue, desc.writer, image,
                            desc.image, required_mip_levels);
    } else {
        auto write_info = ImageWriteInfo{
            .src_layout = vk::ImageLayout::eUndefined,
            .dst_layout = vk::ImageLayout::eShaderReadOnlyOptimal,
            .target_level = 0};
        desc.writer.write_image_packed(desc.device, image, *desc.image,
                                       desc.queue, write_info);
    }

    auto texture = Texture{desc.sampler, std::move(image)};

    return texture;
}
