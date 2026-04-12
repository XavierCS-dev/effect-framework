#include "effect_common/debug/debug.hpp"
#include "effect_renderer/image/image_data.hpp"
#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/image/image.hpp"
#include "effect_vulkan/transfer/data_writer.hpp"
#include "vulkan/vulkan.hpp"
#include <array>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::renderer::vulkan;

void DataWriter::destroy(const Device& device) {
    m_staging_buffer.destroy(device);
}

void DataWriter::write_image_packed(const Device& device, const Image& image,
                                    const renderer::ImageData& img_data,
                                    const Queue& queue,
                                    ImageWriteInfo write_info) {
    effect::verify(
        write_info.target_level < image.subresource_range().levelCount,
        std::source_location::current(), "Target mip level is out of range");
    size_t data_size = img_data.width * img_data.height * img_data.channels *
                       img_data.channel_byte_size;
    std::vector<unsigned char> data(img_data.data, img_data.data + data_size);

    auto dst_block = write_bytes<unsigned char>(device, queue, data,
                                                m_staging_buffer.unmanaged(),
                                                m_staging_buffer.allocator());

    auto image_range = image.subresource_range();
    queue.instant_submit(device, [&](vk::CommandBuffer cmd) {
        auto image_barrier =
            vk::ImageMemoryBarrier2{}
                .setSrcStageMask({})
                .setSrcAccessMask({})
                .setDstStageMask(vk::PipelineStageFlagBits2::eAllTransfer)
                .setDstAccessMask(vk::AccessFlagBits2::eTransferWrite)
                .setOldLayout(write_info.src_layout)
                .setNewLayout(vk::ImageLayout::eTransferDstOptimal)
                .setSrcQueueFamilyIndex(vk::QueueFamilyIgnored)
                .setDstQueueFamilyIndex(vk::QueueFamilyIgnored)
                .setImage(image.image())
                .setSubresourceRange(image_range);
        auto dependency_info =
            vk::DependencyInfo{}.setImageMemoryBarriers(image_barrier);
        cmd.pipelineBarrier2(dependency_info);

        auto buffer_copy =
            vk::BufferImageCopy{} // element is bytes, so fine
                .setBufferOffset(dst_block.offset)
                .setImageSubresource(
                    vk::ImageSubresourceLayers{}
                        .setAspectMask(image_range.aspectMask)
                        .setBaseArrayLayer(image_range.baseArrayLayer)
                        .setLayerCount(image_range.layerCount)
                        .setMipLevel(write_info.target_level))
                .setImageExtent(vk::Extent3D{image.extent().width,
                                             image.extent().height, 1});
        cmd.copyBufferToImage(m_staging_buffer.buffer(), image.image(),
                              vk::ImageLayout::eTransferDstOptimal,
                              buffer_copy);

        auto image_barrier_after =
            vk::ImageMemoryBarrier2{}
                .setSrcStageMask(vk::PipelineStageFlagBits2::eAllTransfer)
                .setSrcAccessMask(vk::AccessFlagBits2::eTransferWrite)
                .setDstStageMask({})
                .setDstAccessMask({})
                .setOldLayout(vk::ImageLayout::eTransferDstOptimal)
                .setNewLayout(write_info.dst_layout)
                .setSrcQueueFamilyIndex(vk::QueueFamilyIgnored)
                .setDstQueueFamilyIndex(vk::QueueFamilyIgnored)
                .setImage(image.image())
                .setSubresourceRange(image_range);
        auto dependency_info_after =
            vk::DependencyInfo{}.setImageMemoryBarriers(image_barrier_after);
        cmd.pipelineBarrier2(dependency_info_after);
    });
}

void DataWriter::blit_image(const Device& device, const Queue& queue,
                            const Image& src, const Image& dst,
                            ImageBlitInfo blit_info) {
    auto src_offsets = std::array<vk::Offset3D, 2>{};
    src_offsets[1] = blit_info.src_offset;
    auto dst_offsets = std::array<vk::Offset3D, 2>{};
    dst_offsets[1] = blit_info.dst_offset;
    auto src_range = src.subresource_range();
    auto dst_range = dst.subresource_range();
    auto blit_region =
        vk::ImageBlit2{}
            .setSrcOffsets(src_offsets)
            .setDstOffsets(dst_offsets)
            .setSrcSubresource(vk::ImageSubresourceLayers{}
                                   .setAspectMask(src_range.aspectMask)
                                   .setBaseArrayLayer(src_range.baseArrayLayer)
                                   .setLayerCount(src_range.layerCount)
                                   .setMipLevel(blit_info.src_level))
            .setDstSubresource(vk::ImageSubresourceLayers{}
                                   .setAspectMask(dst_range.aspectMask)
                                   .setBaseArrayLayer(dst_range.baseArrayLayer)
                                   .setLayerCount(dst_range.layerCount)
                                   .setMipLevel(blit_info.dst_level));

    auto image_blit =
        vk::BlitImageInfo2{}
            .setSrcImage(src.image())
            .setDstImage(dst.image())
            .setFilter(blit_info.filter)
            .setSrcImageLayout(blit_info.src_layout)
            .setDstImageLayout(vk::ImageLayout::eTransferDstOptimal)
            .setRegions(blit_region);

    auto blit_range = dst_range;
    blit_range.setBaseMipLevel(blit_info.dst_level).setLevelCount(1);

    queue.instant_submit(device, [&](vk::CommandBuffer cmd) {
        auto image_barrier =
            vk::ImageMemoryBarrier2{}
                .setSrcStageMask({})
                .setSrcAccessMask({})
                .setDstStageMask(vk::PipelineStageFlagBits2::eAllTransfer)
                .setDstAccessMask(vk::AccessFlagBits2::eTransferWrite)
                .setOldLayout(blit_info.dst_old_layout)
                .setNewLayout(vk::ImageLayout::eTransferDstOptimal)
                .setSrcQueueFamilyIndex(vk::QueueFamilyIgnored)
                .setDstQueueFamilyIndex(vk::QueueFamilyIgnored)
                .setImage(dst.image())
                .setSubresourceRange(blit_range);

        auto depency_info =
            vk::DependencyInfo{}.setImageMemoryBarriers(image_barrier);

        cmd.pipelineBarrier2(depency_info);
        cmd.blitImage2(image_blit);

        auto image_barrier_after =
            vk::ImageMemoryBarrier2{}
                .setSrcStageMask(vk::PipelineStageFlagBits2::eAllTransfer)
                .setSrcAccessMask(vk::AccessFlagBits2::eTransferWrite)
                .setDstStageMask({})
                .setDstAccessMask({})
                .setOldLayout(vk::ImageLayout::eTransferDstOptimal)
                .setNewLayout(blit_info.dst_new_layout)
                .setSrcQueueFamilyIndex(vk::QueueFamilyIgnored)
                .setDstQueueFamilyIndex(vk::QueueFamilyIgnored)
                .setImage(dst.image())
                .setSubresourceRange(blit_range);
        auto dependency_info_after =
            vk::DependencyInfo{}.setImageMemoryBarriers(image_barrier_after);
        cmd.pipelineBarrier2(dependency_info_after);
    });
}
