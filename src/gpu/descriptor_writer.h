#ifndef EFFECT_DESCRIPTOR_WRITER_H
#define EFFECT_DESCRIPTOR_WRITER_H

#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

// Curiously recurring template pattern
template <typename WriteDescriptorType>
struct WriteDescriptor { // These common functions need to be implemented for
                         // this stuct
    vk::DescriptorSet set{nullptr};
    vk::DescriptorType type{};
    uint32_t binding{0};
    uint32_t descriptor_count{0};
    // starting element in the array or starting byte in binding offset
    uint32_t array_element{0};
    WriteDescriptorType& set_set(vk::DescriptorSet set);
    WriteDescriptorType& set_type(vk::DescriptorType type);
    WriteDescriptorType& set_binding(uint32_t binding);
    WriteDescriptorType& set_descriptor_count(uint32_t descriptor_count);
    WriteDescriptorType& set_array_element(uint32_t array_element);
};

// Haven't figured out how to reduce the duplication here..., apart from
// templates
struct WriteImageDescriptor : public WriteDescriptor<WriteImageDescriptor> {
    vk::Sampler sampler{nullptr};
    vk::ImageView image_view{nullptr};
    vk::ImageLayout image_layout{};

    WriteImageDescriptor& set_sampler(vk::Sampler sampler);
    WriteImageDescriptor& set_image_view(vk::ImageView image_view);
    WriteImageDescriptor& set_image_layout(vk::ImageLayout image_layout);
};

// Used to describe write information
// eg, binding, buffer, etc
struct WriteBufferDescriptor : public WriteDescriptor<WriteBufferDescriptor> {
    vk::Buffer buffer{nullptr};
    // offset from start of buffer
    vk::DeviceSize offset{};
    // The number of bytes from the offset to the end of the buffer you want the
    // shader to have
    vk::DeviceSize range{};

    WriteBufferDescriptor& set_buffer(vk::Buffer buffer);
    WriteBufferDescriptor& set_offset(vk::DeviceSize offset);
    WriteBufferDescriptor& set_range(vk::DeviceSize range);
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
