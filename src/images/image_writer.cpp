#include "image_writer.h"
#include "command_pool.h"
#include "effect_debug.h"
#include "image.h"
#include "image_descriptors.h"
#include "vulkan_handles.h"
#include <print>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>
#include <vulkan/vulkan_to_string.hpp>

using namespace effect;

void ImageWriter::copy(ImageCopyDescriptor& copy_info, CommandPool& pool,
                       VulkanHandles& handles) {
    pool.record(
        [&](vk::CommandBuffer buffer) {
            buffer.copyImage(copy_info.src->image(), copy_info.src->layout(),
                             copy_info.dst->image(), copy_info.dst->layout(),
                             copy_info.regions);
            return EffectError::Success;
        },
        handles);
}

void ImageWriter::blit(ImageBlitDescriptor& copy_info, CommandPool& pool,
                       VulkanHandles& handles) {
    pool.record(
        [&](vk::CommandBuffer buffer) {
            auto blit_info = vk::BlitImageInfo2{}
                                 .setSrcImage(copy_info.src->image())
                                 .setDstImage(copy_info.dst->image())
                                 .setSrcImageLayout(copy_info.src->layout())
                                 .setDstImageLayout(copy_info.dst->layout())
                                 .setRegions(copy_info.regions)
                                 .setFilter(copy_info.filter)
                                 .setPNext(copy_info.next);
            buffer.blitImage2(blit_info);
            return EffectError::Success;
        },
        handles);
}

void ImageWriter::copy_buffer_to_image(BufferToImageDescriptor& copy_info,
                                       CommandPool& pool,
                                       VulkanHandles& handles) {
    pool.record(
        [&](vk::CommandBuffer buffer) {
            auto op_info = vk::CopyBufferToImageInfo2{}
                               .setSrcBuffer(copy_info.src)
                               .setDstImage(copy_info.dst->image())
                               .setDstImageLayout(copy_info.dst->layout())
                               .setRegions(copy_info.regions)
                               .setPNext(copy_info.next);
            buffer.copyBufferToImage2(op_info);
            return EffectError::Success;
        },
        handles);
}

void ImageWriter::transition_image(ImageTransitionDescriptor transition_info,
                                   VulkanHandles& handles, CommandPool& pool) {
    pool.record(
        [&](vk::CommandBuffer cmd) {
            // Gotta figure out how to set these based on previous image
            // usage, etc
            // May or may not need additional info in descriptor
            // May be easier to just ask the user..., especially about dst,
            // src can be inferred
            vk::PipelineStageFlags2 dst_mask = transition_info.dst_stage;
            vk::AccessFlags2 dst_access = transition_info.dst_access;
            auto subresource_layers = transition_info.src->subresource_layers();
            auto image_barrier =
                vk::ImageMemoryBarrier2{}
                    .setSrcStageMask(transition_info.src->stage_flags())
                    .setSrcAccessMask(transition_info.src->access_flags())
                    .setDstStageMask(transition_info.dst_stage)
                    .setDstAccessMask(transition_info.dst_access)
                    .setImage(transition_info.src->image())
                    .setSubresourceRange(
                        vk::ImageSubresourceRange{}
                            .setBaseArrayLayer(0)
                            .setBaseMipLevel(0)
                            .setLayerCount(vk::RemainingArrayLayers)
                            .setLevelCount(vk::RemainingMipLevels)
                            .setAspectMask(transition_info.dst_aspect));
            auto dependency_info = vk::DependencyInfo{}
                                       .setImageMemoryBarrierCount(1)
                                       .setImageMemoryBarriers(image_barrier);
            cmd.pipelineBarrier2(dependency_info);

            transition_info.src->m_stage_flags = transition_info.dst_stage;
            transition_info.src->m_access_flags = transition_info.dst_access;
            return EffectError::Success;
        },
        handles);
}

vk::PipelineStageFlagBits2 effect::layout_to_flags(vk::ImageLayout layout) {
    switch (layout) {
    case (vk::ImageLayout::eUndefined):
        return vk::PipelineStageFlagBits2::eTopOfPipe;
    case (vk::ImageLayout::eColorAttachmentOptimal):
        return vk::PipelineStageFlagBits2::eColorAttachmentOutput;
    case (vk::ImageLayout::eTransferDstOptimal):
    case (vk::ImageLayout::eTransferSrcOptimal):
        return vk::PipelineStageFlagBits2::eTransfer;
    case (vk::ImageLayout::ePresentSrcKHR):
        return vk::PipelineStageFlagBits2::eBottomOfPipe;
    default:
        std::println("Layout to flags for {} unimplemented!",
                     vk::to_string(layout));
        std::abort();
    }
}
