#include "frame_data.h"
#include "vk_init.h"
#include <print>

namespace effect {

FrameDataBuilder &FrameDataBuilder::set_buffer_count(uint32_t buffer_count) {
    this->buffer_count = buffer_count;
    return *this;
}

FrameDataBuilder &
FrameDataBuilder::set_queue_family_index(uint32_t queue_family_index) {
    this->queue_family_index = queue_family_index;
    return *this;
}

FrameDataBuilder &
FrameDataBuilder::set_flags(vk::CommandPoolCreateFlags flags) {
    this->flags = flags;
    return *this;
}

FrameDataBuilder &FrameDataBuilder::set_device(vk::Device device) {
    this->device = device;
    return *this;
}

FrameData FrameDataBuilder::build() {
    if (this->device == nullptr) {
        std::println("Error (FrameDataBuilder::build): Device not initialised");
        std::abort();
    }

    auto command_pool_info =
        init::command_pool_create_info(this->queue_family_index, this->flags);
    auto command_pool = device.createCommandPool(command_pool_info);
    auto buffer_info =
        init::command_buffer_allocate_info(command_pool, this->buffer_count);
    auto command_buffer = device.allocateCommandBuffers(buffer_info).at(0);
    return FrameData{command_pool, command_buffer};
}

} // namespace effect
