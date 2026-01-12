#ifndef EFFECT_VULKAN_TEXTURE_POOL_H
#define EFFECT_VULKAN_TEXTURE_POOL_H

#include "effect_renderer/common.hpp"
#include "effect_renderer/gen_vec/gen_vec.hpp"
#include "effect_renderer/image/image_data.hpp"
#include "effect_vulkan/descriptors/descriptor_pool.h"
#include "effect_vulkan/descriptors/descriptor_set.h"
#include "effect_vulkan/queue/queue.h"
#include "effect_vulkan/texture/sampler.h"
#include "effect_vulkan/texture/texture.h"
#include "effect_vulkan/transfer/data_writer.h"
#include <cstdint>
#include <effect_renderer/image/image_data.hpp>
#include <effect_renderer/util/util_macros.hpp>
#include <unordered_map>
#include <utility>
#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>
namespace effect::api::vulkan {

// TexturePool is a memory bug waiting to happen...needs a better implementation
// Perhaps replace the class with a function
// then for id tracking, including in scene, just a custom generational vector?
class TexturePool {
  public:
    GETTER(descriptor_set)

    TexturePool(DescriptorPool descriptor_pool, DescriptorSet descriptor_set,
                uint32_t texture_limit, uint32_t sampler_limit)
        : m_descriptor_pool{std::move(descriptor_pool)},
          m_descriptor_set{descriptor_set}, m_texture_limit{texture_limit},
          m_sampler_limit{sampler_limit} {}

    TexturePool(const TexturePool&) = delete;
    TexturePool& operator=(const TexturePool&) = delete;
    TexturePool(TexturePool&& other)
        : m_descriptor_pool{std::move(other.m_descriptor_pool)},
          m_descriptor_set(std::move(other.m_descriptor_set)),
          m_samplers{std::move(other.m_samplers)},
          m_textures{std::move(other.m_textures)},
          m_texture_limit{other.m_texture_limit},
          m_sampler_limit{other.m_sampler_limit} {}
    TexturePool& operator=(TexturePool&&) = delete;
    ~TexturePool() = default;

    [[nodiscard]]
    renderer::TextureID create_texture(const Device& device, const Queue& queue,
                                       DataWriter& writer,
                                       const renderer::ImageData& img_data,
                                       renderer::SamplerID sampler_id);

    [[nodiscard]]
    renderer::SamplerID create_sampler(const Device& device,
                                       const SamplerInfo& sampler_info);

    void remove_texture(const Device& device, renderer::TextureID texture);
    void remove_sampler(const Device& device, renderer::SamplerID sampler);

    bool contains_sampler(renderer::SamplerID id);
    bool contains_texture(renderer::TextureID id);

    void destroy(const Device& device);

  private:
    DescriptorPool m_descriptor_pool;
    DescriptorSet m_descriptor_set;
    renderer::GenVec<vk::Sampler> m_samplers{};
    renderer::GenVec<Texture> m_textures{};
    uint32_t m_texture_limit{};
    uint32_t m_sampler_limit{};
};

} // namespace effect::api::vulkan

#endif
