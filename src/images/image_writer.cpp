#include "image_writer.h"
#include "commands.h"
#include "effect_debug.h"
#include "vulkan_handles.h"

using namespace effect;

void ImageWriter::copy(ImageCopyDescriptor copy_info, CommandPool& pool,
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
