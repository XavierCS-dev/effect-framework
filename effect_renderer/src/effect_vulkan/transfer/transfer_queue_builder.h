#ifndef EFFECT_VULKAN_TRANSFER_QUEUE_BUILDER_H
#define EFFECT_VULKAN_TRANSFER_QUEUE_BUILDER_H

#include "effect_common/util/util_macros.hpp"
#include "effect_vulkan/queue/queue.h"
#include "effect_vulkan/transfer/transfer_queue.h"
namespace effect::api::vulkan {

class TransferQueueBuilder {
  public:
    TransferQueue build(const Device& device, const Queue& queue);

  private:
};

} // namespace effect::api::vulkan

#endif
