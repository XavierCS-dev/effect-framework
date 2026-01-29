#ifndef EFFECT_VULKAN_TRANSFER_QUEUE_H
#define EFFECT_VULKAN_TRANSFER_QUEUE_H

#include "effect_common/util/util_macros.hpp"
#include "effect_vulkan/device/device.h"
#include "vulkan/vulkan.hpp"
#include <cstdint>
#include <vulkan/vulkan.hpp>

namespace effect::api::vulkan {

// Temporary, so we don't import the real buffer
// The "real" buffer will just contain an ID in the future, + any other
// information the transfer system needs
template <typename T> class UnmanagedBuffer;
class Image;

class TransferQueue {
  public:
    GETTER(timeline_semaphore)
    GETTER(semaphore_target)
    template <typename T>
    void transfer(std::span<T> data, UnmanagedBuffer<T> dst,
                  uint64_t dst_offset);
    void transfer_image(std::span<uint8_t> data, Image dst);

    template <typename T, typename U>
    void copy_buffers(UnmanagedBuffer<T> src, UnmanagedBuffer<U> dst,
                      uint64_t src_offset, uint64_t dst_offset);

    template <typename T>
    void resize_buffer(UnmanagedBuffer<T> buffer, uint64_t length);

    void begin_frame();
    void destroy(const Device& device);

  private:
    vk::Queue m_queue;
    vk::CommandPool m_cmd_pool;
    vk::CommandBuffer m_cmd;
    vk::Buffer m_staging_buffer;
    vk::Semaphore m_timeline_semaphore;
    uint64_t m_semaphore_target;
};

} // namespace effect::api::vulkan

#endif
