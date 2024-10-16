#include "queue_data.h"
#include "VkBootstrap.h"

namespace effect {

namespace init {

QueueData get_queue_data(const vkb::Device &vkb_device,
                         vkb::QueueType queue_type) {
    auto queue = vkb_device.get_queue(queue_type).value();
    auto queue_family = vkb_device.get_queue_index(queue_type).value();
    return QueueData{.queue = queue, .queue_family = queue_family};
}

} // namespace init
  // namespace init
} // namespace effect
