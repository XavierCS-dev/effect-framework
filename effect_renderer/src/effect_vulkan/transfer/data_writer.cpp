#include "effect_renderer/image/image_data.hpp"
#include "effect_vulkan/buffers/buffer.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/image/image.h"
#include "effect_vulkan/transfer/data_writer.h"
#include <print>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

void DataWriter::destroy(const Device& device) {
    m_staging_buffer.destroy(device);
}

void DataWriter::write_image_packed(const Device& device, Texture& texure,
                                    const renderer::ImageData& img_data,
                                    const Queue& queue,
                                    vk::ImageLayout dst_layout) {
    auto& image = texure.image;
    size_t data_size = img_data.width * img_data.height * img_data.channels *
                       img_data.channel_byte_size;
    std::vector<unsigned char> data(img_data.data, img_data.data + data_size);

    auto dst_block = write_bytes<unsigned char>(device, queue, data,
                                                m_staging_buffer.unmanaged(),
                                                m_staging_buffer.allocator());

    queue.instant_submit(device, [&](vk::CommandBuffer cmd) {
        auto subresource_range =
            vk::ImageSubresourceRange{}
                .setAspectMask(vk::ImageAspectFlagBits::eColor)
                .setBaseMipLevel(0)
                .setLevelCount(1)
                .setBaseArrayLayer(0)
                .setLayerCount(1);
        auto image_barrier =
            vk::ImageMemoryBarrier2{}
                .setSrcStageMask({})
                .setSrcAccessMask({})
                .setDstStageMask(vk::PipelineStageFlagBits2::eAllTransfer)
                .setDstAccessMask(vk::AccessFlagBits2::eTransferWrite)
                .setOldLayout(vk::ImageLayout::eUndefined)
                .setNewLayout(vk::ImageLayout::eTransferDstOptimal)
                .setSrcQueueFamilyIndex(vk::QueueFamilyIgnored)
                .setDstQueueFamilyIndex(vk::QueueFamilyIgnored)
                .setImage(image.image())
                .setSubresourceRange(subresource_range);
        auto dependency_info =
            vk::DependencyInfo{}.setImageMemoryBarriers(image_barrier);
        cmd.pipelineBarrier2(dependency_info);

        auto buffer_copy =
            vk::BufferImageCopy{} // element is bytes, so fine
                .setBufferOffset(dst_block.element_offset)
                .setImageSubresource(
                    vk::ImageSubresourceLayers{}
                        .setAspectMask(vk::ImageAspectFlagBits::eColor)
                        .setBaseArrayLayer(0)
                        .setLayerCount(1)
                        .setMipLevel(0))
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
                .setNewLayout(dst_layout)
                .setSrcQueueFamilyIndex(vk::QueueFamilyIgnored)
                .setDstQueueFamilyIndex(vk::QueueFamilyIgnored)
                .setImage(image.image())
                .setSubresourceRange(subresource_range);
        auto dependency_info_after =
            vk::DependencyInfo{}.setImageMemoryBarriers(image_barrier_after);
        cmd.pipelineBarrier2(dependency_info_after);
    });
}
