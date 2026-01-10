#ifndef EFFECT_VULKAN_GRAPHICS_HANDLES_IMPL_H
#define EFFECT_VULKAN_GRAPHICS_HANDLES_IMPL_H

#include "effect_renderer/renderer/graphics_handles.hpp"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/queue/queue.h"
#include "effect_vulkan/transfer/data_writer.h"
namespace effect::renderer {
class GraphicsHandles {
  public:
    api::vulkan::Device& device;
    api::vulkan::Queue& queue;
    api::vulkan::DataWriter& writer;
};
} // namespace effect::renderer

#endif
