#ifndef EFFECT_VULKAN_DESCRIPTOR_POOL_H
#define EFFECT_VULKAN_DESCRIPTOR_POOL_H

#include "effect/util/util_macros.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>
namespace effect::api::vulkan {

struct DescriptorSet {
    vk::DescriptorSet set{};
    vk::DescriptorType type{};
    vk::DescriptorSetLayout layout{};
};

class DescriptorPool {
  public:
    GETTER_PRIVATE(draw_image_set)
    DescriptorPool(vk::Device device, vk::DescriptorPool pool,
                   DescriptorSet draw_image_set)
        : m_device{device}, m_pool{pool}, m_draw_image_set{draw_image_set} {}

    void update_draw_image(vk::DescriptorImageInfo image_info);

    void destroy();

  private:
    vk::Device m_device;
    vk::DescriptorPool m_pool{};
    DescriptorSet m_draw_image_set{};
};

class DescriptorPoolBuilder {
  public:
    DescriptorPool build(vk::Device device);

  private:
};

} // namespace effect::api::vulkan

#endif
