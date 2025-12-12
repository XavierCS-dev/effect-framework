#ifndef EFFECT_VULKAN_TEXTURE_POOL_H
#define EFFECT_VULKAN_TEXTURE_POOL_H

#include "effect/image/image_data.h"
#include "effect/util/util_macros.h"
#include "effect_vulkan/common.h"
#include "effect_vulkan/descriptors/descriptor_pool.h"
#include "effect_vulkan/descriptors/descriptor_set.h"
#include "effect_vulkan/queue/queue.h"
#include "effect_vulkan/texture/texture.h"
#include "effect_vulkan/transfer/data_writer.h"
#include <cstdint>
#include <unordered_map>
#include <utility>
#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>
namespace effect::api::vulkan {

class TexturePool {
  public:
    GETTER_EMBEDDED_PUB(descriptor_set, layout)
    GETTER_EMBEDDED_PUB(descriptor_set, set)

    TexturePool(DescriptorPool descriptor_pool, DescriptorSet descriptor_set,
                uint32_t texture_limit)
        : m_descriptor_pool{std::move(descriptor_pool)},
          m_descriptor_set{descriptor_set}, m_texture_limit{texture_limit} {}

    TexturePool(const TexturePool&) = delete;
    TexturePool& operator=(const TexturePool&) = delete;
    TexturePool(TexturePool&& other)
        : m_descriptor_pool{std::move(other.m_descriptor_pool)},
          m_descriptor_set{std::exchange(other.m_descriptor_set, {})},
          m_texture_limit{other.m_texture_limit} {}
    TexturePool& operator=(TexturePool&&) = delete;
    ~TexturePool() = default;

    const Texture& create_texture(const Device& device, const Queue& queue,
                                  DataWriter& writer, const ImageData& img_data,
                                  SamplerID sampler);

    const SamplerID create_sampler(const Device& device, const Queue& queue,
                                   DataWriter& data_writer,
                                   const SamplerInfo& sampler_info);

    void remove_texture(TextureID id, const Device& device);

    void destroy(const Device& device);

  private:
    TextureID next_id();

    DescriptorPool m_descriptor_pool;
    DescriptorSet m_descriptor_set;
    uint32_t m_texture_limit;
    std::unordered_map<SamplerID, vk::Sampler> m_samplers;
    std::unordered_map<TextureID, Texture> m_textures{};
    std::vector<TextureID> m_free_ids{};
    TextureID m_current_id{};
};

} // namespace effect::api::vulkan

#endif
