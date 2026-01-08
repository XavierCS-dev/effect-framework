#ifndef EFFECT_VULKAN_TRANSFER_QUEUE_BUILDER_H
#define EFFECT_VULKAN_TRANSFER_QUEUE_BUILDER_H

/* #include "effect/util/util_macros.h"
#include "effect_vulkan/common.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/transfer/transfer_queue.h"
#include <cstdint>
#include <vector>

namespace effect::api::vulkan {

// Cases to consider:
// Only one queue can do transfer and it is shared with graphics queue
// No queues can do transfer
// There is a transfer queue separate from the graphics queue
// MUST: If the queue is shared, submits must not happen on different threads

class TransferQueueBuilder {
  public:
    SETTER(vk::Queue, queue, queue)
    SETTER(uint32_t, queue_family, family);

    TransferQueue build(const Device& device);

    vk::Queue queue{nullptr};
    std::optional<uint32_t> queue_family{};

  private:
};

} // namespace effect::api::vulkan */

#endif
