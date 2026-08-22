#include "VkBootstrap.h"
#include "effect_vulkan/device/device.hpp"
#include <vulkan/vulkan.hpp>

using namespace effect::renderer::vulkan;

vk::DeviceAddress
Device::get_buffer_address(const UnmanagedBuffer& buffer) const {
    auto buffer_address_info =
        vk::BufferDeviceAddressInfo{}.setBuffer(buffer.buffer);
    return m_device.getBufferAddress(&buffer_address_info);
}

void Device::update_descriptor_sets(const DescriptorSet& set,
                                    const DescriptorWriteDesc& desc) const {
    auto image_descriptor_info = vk::DescriptorImageInfo{}
                                     .setImageLayout(desc.image_layout)
                                     .setImageView(desc.image_view)
                                     .setSampler(desc.sampler);

    auto write = vk::WriteDescriptorSet{}
                     .setDescriptorCount(1)
                     .setDescriptorType(desc.type)
                     .setDstBinding(desc.binding)
                     .setDstArrayElement(desc.array_element)
                     .setDstSet(set.set)
                     .setImageInfo(image_descriptor_info);

    m_device.updateDescriptorSets(write, {});
}

void Device::destroy() {
    m_device.destroy(m_pool);
    vmaDestroyAllocator(m_allocator);
    vkb::destroy_device(m_vkb_device);
}
