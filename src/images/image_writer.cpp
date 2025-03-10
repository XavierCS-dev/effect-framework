#include "image_writer.h"
#include "commands.h"
#include "effect_debug.h"
#include "image.h"
#include "vulkan_handles.h"
#include <vulkan/vulkan_structs.hpp>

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
