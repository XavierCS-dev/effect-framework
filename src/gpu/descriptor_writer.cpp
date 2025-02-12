#include "descriptor_writer.h"
#include <type_traits>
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
    device.updateDescriptorSets(this->descriptor_writes, nullptr);
    this->descriptor_writes.clear();
}

template <typename T>
void DescriptorWriter::write_descriptors(vk::Device device, T& write) {
    static_assert(std::is_base_of<WriteDescriptor<T>, T>::value,
                  "DescriptorWriter::write_descriptors: found T that wasn't a "
                  "WriteDescriptor");
    auto write_info = init_descriptor_write_info(write);
    device.updateDescriptorSets(write_info, nullptr);
}

template <typename T>
void DescriptorWriter::write_descriptors(vk::Device device,
                                         std::span<T> writes) {
    static_assert(std::is_base_of<WriteDescriptor<T>, T>::value,
                  "DescriptorWriter::write_descriptors: found T that wasn't a "
                  "WriteDescriptor");
    std::vector<vk::WriteDescriptorSet> write_infos{};
    for (auto& write : writes) {
        write_infos.emplace_back(init_descriptor_write_info(write));
    }
    device.updateDescriptorSets(write_infos, nullptr);
}

template <typename T>
void DescriptorWriter::write_descriptors_queued(std::span<T> writes) {
    static_assert(std::is_base_of<WriteDescriptor<T>, T>::value,
                  "DescriptorWriter::write_descriptors: found T that wasn't a "
                  "WriteDescriptor");
    // I thought about using a reserve here..but that would lead to a memory
    // leak.
    for (auto& write : writes) {
        this->descriptor_writes.emplace_back(init_descriptor_write_info(write));
    }
}

template <typename T>
void DescriptorWriter::write_descriptors_queued(T& write) {
    static_assert(std::is_base_of<WriteDescriptor<T>, T>::value,
                  "DescriptorWriter::write_descriptors: found T that wasn't a "
                  "WriteDescriptor");
    this->descriptor_writes.emplace_back(init_descriptor_write_info(write));
}
