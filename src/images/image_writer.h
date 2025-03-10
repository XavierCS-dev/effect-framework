#ifndef EFFECT_IMAGE_WRITER_H
#define EFFECT_IMAGE_WRITER_H

#include "commands.h"
#include "image.h"
#include "util_macros.h"
#include "vulkan_handles.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

struct ImageCopyDescriptor {
    SETTER_PTR(Image, src, src)
    SETTER_PTR(Image, dst, dst)
    SETTER(std::vector<vk::ImageCopy>, regions, regions)
    SETTER_EMPLACE(vk::ImageCopy, regions, region)

    Image* src{nullptr};
    Image* dst{nullptr};
    std::vector<vk::ImageCopy> regions{};
};

class ImageWriter {
    void copy(ImageCopyDescriptor copy_info, CommandPool& pool,
              VulkanHandles& handles);
};

} // namespace effect

#endif
