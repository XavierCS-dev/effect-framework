#include "effect_vulkan/buffers/buffer_builder.h"
#include "effect_vulkan/buffers/buffer_writer_builder.h"
#include "vk_mem_alloc.h"
#include <vulkan/vulkan_enums.hpp>

using namespace effect::api::vulkan;

BufferWriter BufferWriterBuilder::build(const Device& device) {
    auto staging_buffer = BufferBuilder{}
                              .set_initial_size(128000000)
                              .set_buffer_type(BufferType::eStaging)
                              .build(device);
    return {std::move(staging_buffer)};
}
