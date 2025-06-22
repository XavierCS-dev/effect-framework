#include "effect_vulkan/util/util.h"
#include "effect/descriptors/descriptors.h"
#include "effect_vulkan/image/colour_attachment.h"
#include <print>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_enums.hpp>

using namespace effect::api::vulkan;

void effect::api::vulkan::check_result(vk::Result result, std::string caller,
                                       bool fatal) {
#ifndef NDEBUG
    if (result != vk::Result::eSuccess) {
        std::println("Effect Vulkan ({}): {}", caller, vk::to_string(result));
        if (fatal) {
            std::abort();
        }
    }
#endif
}

vk::Rect2D effect::api::vulkan::as_vulkan(Rect2D rect) {
    return {
        vk::Offset2D{
            rect.offset.x,
            rect.offset.y,
        },
        vk::Extent2D{rect.extent.width, rect.extent.height},
    };
}

vk::RenderingAttachmentInfo
effect::api::vulkan::as_vulkan(ColourAttachment attachment) {
    auto clear_value =
        vk::ClearValue{}.setColor(vk::ClearColorValue{}.setFloat32(
            {attachment.clear_colour.r, attachment.clear_colour.b,
             attachment.clear_colour.g, attachment.clear_colour.a}));

    vk::AttachmentLoadOp load_op;
    vk::AttachmentStoreOp store_op;

    switch (attachment.load_op) {
    case effect::AttachmentLoadOps::CLEAR:
        load_op = vk::AttachmentLoadOp::eClear;
        break;
    case effect::AttachmentLoadOps::LOAD:
        load_op = vk::AttachmentLoadOp::eLoad;
        break;
    };
    switch (attachment.store_op) {
    case effect::AttachmentStoreOps::STORE:
        store_op = vk::AttachmentStoreOp::eStore;
        break;
    };

    return vk::RenderingAttachmentInfo{}
        .setImageView(attachment.view)
        .setImageLayout(attachment.layout)
        .setClearValue(clear_value)
        .setStoreOp(store_op)
        .setLoadOp(load_op);
}

vk::Format effect::api::vulkan::as_vulkan(effect::Format format) {
    switch (format) {
    case effect::Format::R16G16B16A16SFLOAT:
        return vk::Format::eR16G16B16A16Sfloat;
    case effect::Format::R8G8B8A8SRGB:
        return vk::Format::eR8G8B8A8Srgb;
    case effect::Format::B8G8R8A8SRGB:
        return vk::Format::eB8G8R8A8Srgb;
    case effect::Format::D32SFLOAT:
        return vk::Format::eD32Sfloat;
    };
    std::println("EFFECT VULKAN (effect::api::vulkan::as_vulkan()): Invalid "
                 "format selected");
    std::abort();
}

VkPresentModeKHR effect::api::vulkan::as_vulkan(effect::PresentMode mode) {
    switch (mode) {
    case effect::PresentMode::VSYNC:
        return VK_PRESENT_MODE_FIFO_KHR;
    case effect::PresentMode::UNLOCKED:
        return VK_PRESENT_MODE_MAILBOX_KHR;
    }
    std::println("EFFECT VULKAN (effect::api::vulkan::as_vulkan()): Invalid "
                 "present mode selected");
    std::abort();
}

vk::Extent3D effect::api::vulkan::as_vulkan(effect::Extent3D extent) {
    return vk::Extent3D{extent.width, extent.height, extent.depth};
}

vk::Extent2D effect::api::vulkan::as_vulkan(effect::Extent2D extent) {
    return vk::Extent2D{extent.width, extent.height};
}

vk::ImageUsageFlags effect::api::vulkan::as_vulkan(effect::ImageUsage usage) {
    switch (usage) {
    case effect::ImageUsage::DRAW_IMAGE:
        return vk::ImageUsageFlagBits::eColorAttachment |
               vk::ImageUsageFlagBits::eSampled;
    case effect::ImageUsage::TEXTURE:
        return vk::ImageUsageFlagBits::eColorAttachment |
               vk::ImageUsageFlagBits::eSampled |
               vk::ImageUsageFlagBits::eTransferDst;
    case effect::ImageUsage::DEPTH:
        return vk::ImageUsageFlagBits::eDepthStencilAttachment;
    }
    std::println("EFFECT VULKAN (effect::api::vulkan::as_vulkan()): Invalid "
                 "image usage selected");
    std::abort();
}
