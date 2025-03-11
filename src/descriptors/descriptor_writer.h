#ifndef EFFECT_DESCRIPTOR_WRITER_H
#define EFFECT_DESCRIPTOR_WRITER_H

#include "util_macros.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

// Curiously recurring template pattern
template <typename WriteDescriptorType> struct WriteDescriptor {

    SETTER_TPL(WriteDescriptorType, vk::DescriptorSet, set, set)
    SETTER_TPL(WriteDescriptorType, vk::DescriptorType, type, type)
    SETTER_TPL(WriteDescriptorType, uint32_t, binding, binding)
    SETTER_TPL(WriteDescriptorType, uint32_t, descriptor_count, count)
    SETTER_TPL(WriteDescriptorType, uint32_t, array_element, element)

    vk::DescriptorSet set{nullptr};
    vk::DescriptorType type{};
    uint32_t binding{0};
    uint32_t descriptor_count{0};
    // starting element in the array or starting byte in binding offset
    uint32_t array_element{0};
};

// Haven't figured out how to reduce the duplication here..., apart from
// templates
struct WriteImageDescriptor : public WriteDescriptor<WriteImageDescriptor> {
    SETTER(vk::Sampler, sampler, sampler)
    SETTER(vk::ImageView, image_view, view)
    SETTER(vk::ImageLayout, image_layout, layout)

    vk::Sampler sampler{nullptr};
    vk::ImageView image_view{nullptr};
    vk::ImageLayout image_layout{};
};

// Used to describe write information
// eg, binding, buffer, etc
struct WriteBufferDescriptor : public WriteDescriptor<WriteBufferDescriptor> {
    SETTER(vk::Buffer, buffer, buffer)
    SETTER(vk::DeviceSize, offset, offset)
    SETTER(vk::DeviceSize, range, range)

    vk::Buffer buffer{nullptr};
    // offset from start of buffer
    vk::DeviceSize offset{};
    // The number of bytes from the offset to the end of the buffer you want the
    // shader to have
    vk::DeviceSize range{};
};

// Figure out how to reduce the duplicated code here with no performance penalty
class DescriptorWriter {
  public:
    template <typename WriteDescriptorType>
    void write_descriptors(vk::Device device,
                           std::span<WriteDescriptorType> writes);
    template <typename WriteDescriptorType>
    void write_descriptors(vk::Device device, WriteDescriptorType& write);
    template <typename WriteDescriptorType>
    void write_descriptors_queued(std::span<WriteDescriptorType> writes);
    template <typename WriteDescriptorType>
    void write_descriptors_queued(WriteDescriptorType& write);
    void flush_queued_writes(vk::Device device);

  private:
    std::vector<vk::WriteDescriptorSet> m_descriptor_writes{};
};

} // namespace effect

#endif
