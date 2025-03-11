#include "descriptor_writer.h"
#include <type_traits>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect;

vk::WriteDescriptorSet
init_descriptor_write_info(WriteBufferDescriptor& write) {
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

vk::WriteDescriptorSet init_descriptor_write_info(WriteImageDescriptor& write) {
    return vk::WriteDescriptorSet{}
        .setDstSet(write.set)
        .setDstBinding(write.binding)
        .setDstArrayElement(write.array_element)
        .setDescriptorCount(write.descriptor_count)
        .setDescriptorType(write.type)
        .setImageInfo(vk::DescriptorImageInfo{}
                          .setImageLayout(write.image_layout)
                          .setImageView(write.image_view)
                          .setSampler(write.sampler));
}

void DescriptorWriter::flush_queued_writes(vk::Device device) {
    device.updateDescriptorSets(this->m_descriptor_writes, nullptr);
    this->m_descriptor_writes.clear();
}

template <typename WriteDescriptorType>
void DescriptorWriter::write_descriptors(vk::Device device,
                                         WriteDescriptorType& write) {
    auto write_info = init_descriptor_write_info(write);
    device.updateDescriptorSets(write_info, nullptr);
}

template <typename WriteDescriptorType>
void DescriptorWriter::write_descriptors(
    vk::Device device, std::span<WriteDescriptorType> writes) {
    std::vector<vk::WriteDescriptorSet> write_infos{};
    for (auto& write : writes) {
        write_infos.emplace_back(init_descriptor_write_info(write));
    }
    device.updateDescriptorSets(write_infos, nullptr);
}

template <typename WriteDescriptorType>
void DescriptorWriter::write_descriptors_queued(
    std::span<WriteDescriptorType> writes) {
    // I thought about using a reserve here..but that would lead to a memory
    // leak.
    for (auto& write : writes) {
        this->m_descriptor_writes.emplace_back(
            init_descriptor_write_info(write));
    }
}

template <typename WriteDescriptorType>
void DescriptorWriter::write_descriptors_queued(WriteDescriptorType& write) {
    this->m_descriptor_writes.emplace_back(init_descriptor_write_info(write));
}
