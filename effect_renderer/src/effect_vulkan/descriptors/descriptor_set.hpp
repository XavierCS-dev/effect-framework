#ifndef EFFECT_VULKAN_DESCRIPTOR_SET_HPP
#define EFFECT_VULKAN_DESCRIPTOR_SET_HPP

#include "effect_renderer/common.hpp"
#include "effect_vulkan/image/image.hpp"
#include "vulkan/vulkan.hpp"
#include <optional>
#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::renderer::vulkan {

struct DescriptorSetLayoutDesc {
    vk::DescriptorSetLayoutCreateInfo layout_info{};
};

struct DescriptorSet {
    vk::DescriptorSet set{nullptr};
};

struct DescriptorWriteDesc {
    vk::DescriptorType type{};
    uint32_t binding{};
    uint32_t array_element{};
    vk::ImageLayout image_layout{};
    vk::ImageView image_view{nullptr};
    vk::Sampler sampler{nullptr};
};

consteval std::array<DescriptorWriteDesc, ImageCapabilities::MaxCapabilities>
get_image_descriptor_writes() {
    std::array<DescriptorWriteDesc, ImageCapabilities::MaxCapabilities>
        writes{};
    writes[ImageCapabilities::Sampled] = DescriptorWriteDesc{
        .type = vk::DescriptorType::eSampledImage,
        .binding = TextureSetBindings::Image,
        .array_element = 0,
        .image_layout = vk::ImageLayout::eShaderReadOnlyOptimal,
        .image_view = nullptr,
        .sampler = nullptr};
    writes[ImageCapabilities::ColourAttachment] = DescriptorWriteDesc{
        .type = vk::DescriptorType::eInputAttachment,
        .binding = 0,
        .array_element = 0,
        .image_layout = vk::ImageLayout::eRenderingLocalRead,
        .image_view = nullptr,
        .sampler = nullptr};
    writes[ImageCapabilities::DepthAttachment] = DescriptorWriteDesc{
        .type = vk::DescriptorType::eInputAttachment,
        .binding = 0,
        .array_element = 0,
        .image_layout = vk::ImageLayout::eRenderingLocalRead,
        .image_view = nullptr,
        .sampler = nullptr};
    writes[ImageCapabilities::Storage] =
        DescriptorWriteDesc{.type = vk::DescriptorType::eStorageImage,
                            .binding = 0,
                            .array_element = 0,
                            .image_layout = vk::ImageLayout::eGeneral,
                            .image_view = nullptr,
                            .sampler = nullptr};
    return writes;
}

struct DescriptorSetLayout {
    vk::DescriptorSetLayout layout;
};

struct BindingSet {
    DescriptorSet set{};
    DescriptorSetLayout layout{};
};

} // namespace effect::renderer::vulkan
#endif
