#include "descriptor_writer.h"
#include <type_traits>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect;

template <typename WriteDescriptorType>
WriteDescriptorType&
WriteDescriptor<WriteDescriptorType>::set_set(vk::DescriptorSet set) {
    this->set = set;
    return *this;
}

template <typename WriteDescriptorType>
WriteDescriptorType&
WriteDescriptor<WriteDescriptorType>::set_type(vk::DescriptorType type) {
    this->type = type;
    return *this;
}

template <typename WriteDescriptorType>
WriteDescriptorType&
WriteDescriptor<WriteDescriptorType>::set_binding(uint32_t binding) {
    this->binding = binding;
    return *this;
}

template <typename WriteDescriptorType>
WriteDescriptorType& WriteDescriptor<WriteDescriptorType>::set_descriptor_count(
    uint32_t descriptor_count) {
    this->descriptor_count = descriptor_count;
    return *this;
}

template <typename WriteDescriptorType>
WriteDescriptorType& WriteDescriptor<WriteDescriptorType>::set_array_element(
    uint32_t array_element) {
    this->array_element = array_element;
    return *this;
}

WriteImageDescriptor& WriteImageDescriptor::set_sampler(vk::Sampler sampler) {
    this->sampler = sampler;
    return *this;
}

WriteImageDescriptor&
WriteImageDescriptor::set_image_view(vk::ImageView image_view) {
    this->image_view = image_view;
    return *this;
}

WriteImageDescriptor&
WriteImageDescriptor::set_image_layout(vk::ImageLayout image_layout) {
    this->image_layout = image_layout;
    return *this;
}

WriteBufferDescriptor& WriteBufferDescriptor::set_buffer(vk::Buffer buffer) {
    this->buffer = buffer;
    return *this;
}

WriteBufferDescriptor&
WriteBufferDescriptor::set_offset(vk::DeviceSize offset) {
    this->offset = offset;
    return *this;
}

WriteBufferDescriptor& WriteBufferDescriptor::set_range(vk::DeviceSize range) {
    this->range = range;
    return *this;
}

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
