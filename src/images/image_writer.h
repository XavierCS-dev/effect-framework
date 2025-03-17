#ifndef EFFECT_IMAGE_WRITER_H
#define EFFECT_IMAGE_WRITER_H

#include "command_pool.h"
#include "image.h"
#include "util_macros.h"
#include "vulkan_handles.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

// Decided I don't think it is worth using CRTP for these 3
struct ImageCopyDescriptor {
    SETTER_PTR(Image, src, src)
    SETTER_PTR(Image, dst, dst)
    SETTER(std::vector<vk::ImageCopy>, regions, regions)
    SETTER_EMPLACE(vk::ImageCopy, regions, region)

    Image* src{nullptr};
    Image* dst{nullptr};
    std::vector<vk::ImageCopy> regions{};
};

struct ImageBlitDescriptor {
    SETTER_PTR(Image, src, src)
    SETTER_PTR(Image, dst, dst)
    SETTER(std::vector<vk::ImageBlit2>, regions, regions)
    SETTER_EMPLACE(vk::ImageBlit2, regions, region)
    SETTER(vk::Filter, filter, filter)
    SETTER(void*, next, next)

    Image* src{nullptr};
    Image* dst{nullptr};
    std::vector<vk::ImageBlit2> regions{};
    vk::Filter filter{};
    void* next{nullptr};
};

struct BufferToImageDescriptor {
    SETTER(vk::Buffer, src, src)
    SETTER_PTR(Image, dst, dst)
    SETTER(std::vector<vk::BufferImageCopy2>, regions, regions)
    SETTER_EMPLACE(vk::BufferImageCopy2, regions, region)
    SETTER(void*, next, next)

    vk::Buffer src{nullptr};
    Image* dst{nullptr};
    std::vector<vk::BufferImageCopy2> regions{};
    void* next{nullptr};
};

class ImageWriter {
    // Multisampled image to multisampled image
    void copy(ImageCopyDescriptor& copy_info, CommandPool& pool,
              VulkanHandles& handles);
    // image to swapchain image
    void blit(ImageBlitDescriptor& blit_info, CommandPool& pool,
              VulkanHandles& handles);

    // create image from a texture
    void copy_buffer_to_image(BufferToImageDescriptor& copy_info,
                              CommandPool& pool, VulkanHandles& handles);
};

} // namespace effect

#endif
