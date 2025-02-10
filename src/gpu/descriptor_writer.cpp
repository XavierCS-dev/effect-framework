#include "descriptor_writer.h"
#include <vulkan/vulkan_structs.hpp>

using namespace effect;

vk::WriteDescriptorSet init_buffer_write_info(WriteBufferDescriptor& write) {
    return vk::WriteDescriptorSet{}
        .setDstSet(write.set)
        .setDstBinding(write.binding)
        .setDstArrayElement(write.array_element)
        .setDescriptorCount(write.descriptor_count)
        .setDescriptorType(write.type)
        .setBufferInfo(vk::DescriptorBufferInfo{}
                           .setBuffer(write.buffer)
                           .setOffset(write.offset)
                           .setRange(write.range));
}

void DescriptorWriter::write_buffers(vk::Device device,
                                     std::span<WriteBufferDescriptor> writes) {
    std::vector<vk::WriteDescriptorSet> write_infos{};
    for (auto& write : writes) {
        write_infos.emplace_back(init_buffer_write_info(write));
    }
    device.updateDescriptorSets(write_infos, nullptr);
}

void DescriptorWriter::write_buffers(vk::Device device,
                                     WriteBufferDescriptor& write) {
    auto write_info = init_buffer_write_info(write);
    device.updateDescriptorSets(write_info, nullptr);
}

void DescriptorWriter::write_buffers_queued(
    std::span<WriteBufferDescriptor> writes) {
    // I thought about using a reserve here..but that would lead to a memory
    // leak.
    for (auto& write : writes) {
        this->descriptor_writes.emplace_back(init_buffer_write_info(write));
    }
}

void DescriptorWriter::write_buffers_queued(WriteBufferDescriptor& write) {
    this->descriptor_writes.emplace_back(init_buffer_write_info(write));
}

void DescriptorWriter::flush_queued_writes(vk::Device device) {
    device.updateDescriptorSets(this->descriptor_writes, nullptr);
    this->descriptor_writes.clear();
}
