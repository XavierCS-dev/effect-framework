#ifndef EFFECT_IMAGE_DESCRIPTORS_H
#define EFFECT_IMAGE_DESCRIPTORS_H

#include "image.h"
#include "util_macros.h"
#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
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

struct ImageBlitDescriptor {
    SETTER(vk::Image, src, src)
    SETTER(vk::Image, dst, dst)
    SETTER(vk::ImageLayout, src_layout, layout)
    SETTER(vk::ImageLayout, dst_layout, layout)
    SETTER(std::vector<vk::ImageBlit2>, regions, regions)
    SETTER_EMPLACE(vk::ImageBlit2, regions, region)
    SETTER(vk::Filter, filter, filter)
    SETTER(void*, next, next)

    vk::Image src{nullptr};
    vk::ImageLayout src_layout{};
    vk::Image dst{nullptr};
    vk::ImageLayout dst_layout{};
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

struct ImageTransitionDescriptor {
    SETTER_PTR(Image, src, src_image)
    SETTER(vk::ImageLayout, dst_layout, layout)
    SETTER(uint32_t, dst_queue_family, family)
    SETTER(vk::PipelineStageFlags2, dst_stage, flags)
    SETTER(vk::AccessFlagBits2, dst_access, flags)
    SETTER(vk::ImageAspectFlags, dst_aspect, flags)

    Image* src{nullptr};
    vk::ImageLayout dst_layout{};
    uint32_t dst_queue_family{};
    vk::PipelineStageFlags2 dst_stage{};
    vk::AccessFlagBits2 dst_access{};
    vk::ImageAspectFlags dst_aspect{};
};

} // namespace effect

#endif
