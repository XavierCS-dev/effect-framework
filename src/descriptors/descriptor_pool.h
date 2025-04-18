#ifndef EFFECT_DESCRIPTOR_POOL_H
#define EFFECT_DESCRIPTOR_POOL_H

#include "util_macros.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect {

class DescriptorPool {
  public:
    GETTER(pool)

    DescriptorPool(vk::DescriptorPool pool) : m_pool{pool} {}

  private:
    vk::DescriptorPool m_pool;
};

} // namespace effect

#endif
