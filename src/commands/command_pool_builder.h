#ifndef EFFECT_COMMAND_POOL_BUILDER_H
#define EFFECT_COMMAND_POOL_BUILDER_H

#include "command_pool.h"
#include "util_macros.h"
#include <vulkan/vulkan.hpp>

namespace effect {
// command buffers pre allocated here upon command pool creation
class CommandPoolBuilder {
  public:
    SETTER(uint32_t, queue_family_index, index)
    CommandPool build(VulkanHandles& handles);

    uint32_t queue_family_index{};

  private:
    std::vector<vk::CommandBuffer> allocate_buffers(vk::CommandPool pool,
                                                    vk::Device device);
};
} // namespace effect

#endif
