#ifndef EFFECT_VULKAN_TRANSFER_QUEUE_H
#define EFFECT_VULKAN_TRANSFER_QUEUE_H

#include "vulkan/vulkan.hpp"
#include <vulkan/vulkan.hpp>

namespace effect::api::vulkan {

class TransferQueue {
  public:
  private:
    vk::Queue m_queue;
    vk::Semaphore m_timeline_semaphore;
    // An issue will be interleaved queue and non queue submissions here
    uint64_t m_submit_index;
};

} // namespace effect::api::vulkan

#endif
