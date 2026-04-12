#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/common.hpp"
#include "effect_vulkan/transfer/data_writer.hpp"

using namespace effect::renderer::vulkan;

DataWriter DataWriter::build(const DataWriterDesc& desc) {
    auto staging_buffer = Buffer<uint8_t>::build_managed(
        BufferDesc{.device = desc.device,
                   .initial_size = 128000000,
                   .type = BufferType::eStaging});
    return {std::move(staging_buffer)};
}
