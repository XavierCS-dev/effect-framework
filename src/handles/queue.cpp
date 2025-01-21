#include "queue.h"
#include "VkBootstrap.h"
#include "queue_data.h"

using namespace effect;

QueueBuilder& QueueBuilder::set_queue_type(vkb::QueueType queue_type) {
    this->queue_type = queue_type;
    return *this;
}

Queue QueueBuilder::build(vkb::Device& vkb_device) {
    auto queue = vkb_device.get_queue(this->queue_type).value();
    auto queue_family = vkb_device.get_queue_index(this->queue_type).value();
    return Queue{.queue = queue, .queue_family = queue_family};
}
