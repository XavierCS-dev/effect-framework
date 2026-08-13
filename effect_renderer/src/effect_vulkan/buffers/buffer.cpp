#include "effect_common/debug/logger.hpp"
#include "effect_vulkan/buffers/buffer.hpp"
#include <vulkan/vk_enum_string_helper.h>

using namespace effect::renderer::vulkan;

size_t UnmanagedBuffer::allocation_size() { return m_allocation_info.size; }

size_t UnmanagedBuffer::item_capacity() {
    return m_allocation_info.size / m_item_size;
}

BufferAllocation effect::renderer::vulkan::allocate_vk_buffer(
    const VmaAllocator& allocator, std::string_view buffer_name,
    BufferType buffer_type, const BufferAllocationInfo& allocation_info,
    size_t item_size) {

    auto info = allocation_info;
    info.buffer_info.size =
        256u * ((info.buffer_info.size * item_size + 255u) / 256u);

    BufferAllocation allocation{};
    VkBuffer buffer{};
    auto alloc_res = vmaCreateBuffer(
        allocator, &info.buffer_info, &info.allocation_info, &buffer,
        &allocation.allocation, &allocation.allocation_info);

    allocation.host_visible = true;

    // Don't know if it is slower to check carefully before hand or fail the
    // allocations and continue
    if (allocation.allocation == nullptr) {
        allocation.host_visible = false;
        if (buffer_type == BufferType::eStaging) {
            effect::log_err(
                std::format("({}) Failed to allocate staging buffer! {}",
                            buffer_name, string_VkResult(alloc_res)),
                std::source_location::current(), true);
        }
        info.allocation_info.flags ^=
            VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT;
        alloc_res = vmaCreateBuffer(
            allocator, &info.buffer_info, &info.allocation_info, &buffer,
            &allocation.allocation, &allocation.allocation_info);
    }
    if (allocation.allocation == nullptr) {
        effect::log_err(std::format("({}) Failed to allocate buffer! {}",
                                    buffer_name, string_VkResult(alloc_res)),
                        std::source_location::current(), true);
    }

    allocation.buffer = static_cast<vk::Buffer>(buffer);
    return allocation;
}
