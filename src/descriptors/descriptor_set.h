#ifndef EFFECT_DESCRIPTOR_SET_H
#define EFFECT_DESCRIPTOR_SET_H

#include "descriptor_pool.h"
#include "image.h"
#include "util_macros.h"
#include "vulkan_handles.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

class DescriptorSet {
  public:
    GETTER(layout)

    DescriptorSet(vk::DescriptorSet set, vk::DescriptorSetLayout layout)
        : m_set{set}, m_layout{layout} {}

    // Change this to take a texture, which will contain and image and a sampler
    void write_image(uint32_t binding, Image& image, vk::Sampler sampler);
    void update(VulkanHandles& handles);

    void destroy(VulkanHandles& handles, DescriptorPool& pool);

  private:
    vk::DescriptorSet m_set;
    vk::DescriptorSetLayout m_layout;
    std::vector<vk::WriteDescriptorSet> m_descriptor_writes{};
};

} // namespace effect

#endif
