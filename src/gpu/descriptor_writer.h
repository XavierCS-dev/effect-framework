#ifndef EFFECT_DESCRIPTOR_WRITER_H
#define EFFECT_DESCRIPTOR_WRITER_H

#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

// Used to describe write information
// eg, binding, buffer, etc
struct WriteBufferDescriptor {
    vk::DescriptorSet set{nullptr};
    vk::DescriptorType type{};
    uint32_t binding{0};
    uint32_t descriptor_count{0};
    // starting element in the array or starting byte in binding offset
    uint32_t array_element{0};
    vk::Buffer buffer{nullptr};
    // offset from start of buffer
    vk::DeviceSize offset{};
    // The number of bytes from the offset to the end of the buffer you want the
    // shader to have
    vk::DeviceSize range{};

    WriteBufferDescriptor& set_set(vk::DescriptorSet set);
    WriteBufferDescriptor& set_type(vk::DescriptorType type);
    WriteBufferDescriptor& set_binding(uint32_t binding);
    WriteBufferDescriptor& set_descriptor_count(uint32_t descriptor_count);
    WriteBufferDescriptor& set_array_element(uint32_t array_element);
    WriteBufferDescriptor& set_buffer(vk::Buffer buffer);
    WriteBufferDescriptor& set_offset(vk::DeviceSize offset);
    WriteBufferDescriptor& set_range(vk::DeviceSize range);
};

class DescriptorWriter {
  public:
    void write_buffers(vk::Device device,
                       std::span<WriteBufferDescriptor> writes);
    void write_buffers(vk::Device device, WriteBufferDescriptor& write);
    void write_buffers_queued(std::span<WriteBufferDescriptor> writes);
    void write_buffers_queued(WriteBufferDescriptor& write);
    void flush_queued_writes(vk::Device device);

  private:
    std::vector<vk::WriteDescriptorSet> descriptor_writes{};
};

} // namespace effect

#endif
