#include "effect_vulkan/transfer/data_writer.h"

using namespace effect::api::vulkan;

DataWriter DataWriter::build(const DataWriterDesc& desc) {
    auto staging_buffer = BufferBuilder<uint8_t>{}
                              .set_initial_size(128000000)
                              .set_buffer_type(BufferType::eStaging)
                              .build_managed(desc.device);
    return {std::move(staging_buffer)};
}
