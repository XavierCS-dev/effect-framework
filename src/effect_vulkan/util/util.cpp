#include "effect_vulkan/util/util.h"
#include "effect/descriptors/descriptors.h"
#include "effect/descriptors/pipeline_descriptors.h"
#include "effect_vulkan/image/colour_attachment.h"
#include <print>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_enums.hpp>

// Using a macro here as with a function, the compiler doesn't realise the abort
// will prevent a null return
#define invalid_selection(type)                                                \
    std::println("EFFECT VULKAN (effect::api::vulkan::as_vulkan()): "          \
                 "Invalid {} selected",                                        \
                 type);                                                        \
    std::abort();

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
effect::api::vulkan::as_vulkan(RenderingAttachment attachment) {
    auto clear_value =
        vk::ClearValue{}.setColor(vk::ClearColorValue{}.setFloat32(
            {attachment.clear_colour.r, attachment.clear_colour.b,
             attachment.clear_colour.g, attachment.clear_colour.a}));

    vk::AttachmentLoadOp load_op;
    vk::AttachmentStoreOp store_op;

    switch (attachment.load_op) {
    case effect::AttachmentLoadOps::Clear:
        load_op = vk::AttachmentLoadOp::eClear;
        break;
    case effect::AttachmentLoadOps::Load:
        load_op = vk::AttachmentLoadOp::eLoad;
        break;
    default:
        invalid_selection("load op");
    };
    switch (attachment.store_op) {
    case effect::AttachmentStoreOps::Store:
        store_op = vk::AttachmentStoreOp::eStore;
        break;
    default:
        invalid_selection("store op");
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
    case effect::Format::R16G16B16A16Sfloat:
        return vk::Format::eR16G16B16A16Sfloat;
    case effect::Format::R8G8B8A8Srgb:
        return vk::Format::eR8G8B8A8Srgb;
    case effect::Format::B8G8R8A8Srgb:
        return vk::Format::eB8G8R8A8Srgb;
    case effect::Format::D32Sfloat:
        return vk::Format::eD32Sfloat;
    };
    invalid_selection("format");
}

VkPresentModeKHR effect::api::vulkan::as_vulkan(effect::PresentMode mode) {
    switch (mode) {
    case effect::PresentMode::Locked:
        return VK_PRESENT_MODE_FIFO_KHR;
    case effect::PresentMode::Unlocked:
        return VK_PRESENT_MODE_MAILBOX_KHR;
    }
    invalid_selection("present mode");
}

vk::Extent3D effect::api::vulkan::as_vulkan(effect::Extent3D extent) {
    return vk::Extent3D{extent.width, extent.height, extent.depth};
}

vk::Extent2D effect::api::vulkan::as_vulkan(effect::Extent2D extent) {
    return vk::Extent2D{extent.width, extent.height};
}

vk::ImageUsageFlags effect::api::vulkan::as_vulkan(effect::ImageUsage usage) {
    switch (usage) {
    case effect::ImageUsage::DrawImage:
        return vk::ImageUsageFlagBits::eColorAttachment |
               vk::ImageUsageFlagBits::eSampled;
    case effect::ImageUsage::Texture:
        return vk::ImageUsageFlagBits::eColorAttachment |
               vk::ImageUsageFlagBits::eSampled |
               vk::ImageUsageFlagBits::eTransferDst;
    case effect::ImageUsage::Depth:
        return vk::ImageUsageFlagBits::eDepthStencilAttachment;
    }
    invalid_selection("image usage");
}

vk::ShaderStageFlagBits
effect::api::vulkan::as_vulkan(effect::ShaderStage stage) {
    switch (stage) {
    case effect::ShaderStage::Compute:
        return vk::ShaderStageFlagBits::eCompute;
    case effect::ShaderStage::Fragment:
        return vk::ShaderStageFlagBits::eFragment;
    case effect::ShaderStage::Vertex:
        return vk::ShaderStageFlagBits::eVertex;
    }
    invalid_selection("shader stage");
}

vk::PrimitiveTopology
effect::api::vulkan::as_vulkan(effect::PrimitiveTopology topolgy) {
    switch (topolgy) {
    case effect::PrimitiveTopology::TriangleList:
        return vk::PrimitiveTopology::eTriangleList;
    }
    invalid_selection("primitive topology");
}

vk::PolygonMode effect::api::vulkan::as_vulkan(effect::PolygonMode mode) {
    switch (mode) {
    case effect::PolygonMode::Fill:
        return vk::PolygonMode::eFill;
    case effect::PolygonMode::Line:
        return vk::PolygonMode::eLine;
    case effect::PolygonMode::Point:
        return vk::PolygonMode::ePoint;
    }
    invalid_selection("polygon mode");
}

vk::FrontFace effect::api::vulkan::as_vulkan(effect::FrontFace face) {
    switch (face) {
    case effect::FrontFace::Clockwise:
        return vk::FrontFace::eClockwise;
    case effect::FrontFace::CounterClockwise:
        return vk::FrontFace::eCounterClockwise;
    }
    invalid_selection("front face");
}

vk::Viewport effect::api::vulkan::as_vulkan(effect::Viewport viewport) {
    return vk::Viewport{viewport.x,         viewport.y,
                        viewport.width,     viewport.height,
                        viewport.min_depth, viewport.max_depth};
}

vk::PipelineBindPoint
effect::api::vulkan::as_vulkan(effect::PipelineBindPoint stage) {
    switch (stage) {
    case effect::PipelineBindPoint::Compute:
        return vk::PipelineBindPoint::eCompute;
    case effect::PipelineBindPoint::Graphics:
        return vk::PipelineBindPoint::eGraphics;
    }
    invalid_selection("pipeline bind point");
}
