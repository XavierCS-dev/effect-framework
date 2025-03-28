#ifndef EFFECT_IMAGE_WRITER_H
#define EFFECT_IMAGE_WRITER_H

#include "command_pool.h"
#include "image_descriptors.h"
#include "vulkan_handles.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

vk::PipelineStageFlagBits2 layout_to_flags(vk::ImageLayout layout);

vk::AccessFlagBits2 usage_to_access(vk::ImageUsageFlagBits usage);

class ImageWriter {
  public:
    // Multisampled image to multisampled image
    static void copy(ImageCopyDescriptor& copy_info, CommandPool& pool,
                     VulkanHandles& handles);
    // image to swapchain image
    static void blit(ImageBlitDescriptor& blit_info, CommandPool& pool,
                     VulkanHandles& handles);

    // create image from a texture
    static void copy_buffer_to_image(BufferToImageDescriptor& copy_info,
                                     CommandPool& pool, VulkanHandles& handles);

    static void transition_image(ImageTransitionDescriptor transition_info,
                                 VulkanHandles& handles, CommandPool& pool);
};

} // namespace effect

#endif
