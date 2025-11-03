#include "effect_vulkan/buffers/buffer.h"
#include "effect_vulkan/buffers/buffer_writer.h"
#include "effect_vulkan/device/device.h"
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

void BufferWriter::destroy(const Device& device) {
    m_staging_buffer.destroy(device);
}
