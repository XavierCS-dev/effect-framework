#ifndef EFFECT_VULKAN_TEXTURE_POOL_HPP
#define EFFECT_VULKAN_TEXTURE_POOL_HPP

#include "effect_common/gen_vec/gen_vec.hpp"
#include "effect_renderer/common.h"
#include "effect_renderer/image/image_data.hpp"
#include "effect_vulkan/descriptors/descriptor_pool.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/queue/queue.hpp"
#include "effect_vulkan/texture/sampler.hpp"
#include "effect_vulkan/texture/texture.hpp"
#include "effect_vulkan/transfer/data_writer.hpp"
#include <cstdint>
#include <effect_common/util/util_macros.hpp>
#include <effect_renderer/image/image_data.hpp>
#include <utility>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>
namespace effect::renderer::vulkan {

struct TexturePoolDesc {
    const Device& device;
    uint32_t texture_limit{};
    uint32_t sampler_limit{};
};

class TexturePool {
  public:
    GETTER(descriptor_set)

    TexturePool(DescriptorPool descriptor_pool, DescriptorSet descriptor_set,
                uint32_t texture_limit, uint32_t sampler_limit)
        : m_descriptor_pool{std::move(descriptor_pool)},
          m_descriptor_set{descriptor_set}, m_texture_limit{texture_limit},
          m_sampler_limit{sampler_limit} {}

    static TexturePool build(const TexturePoolDesc& desc);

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
    EfeTextureID create_texture(const Device& device, const Queue& queue,
                                DataWriter& writer,
                                const renderer::ImageData& img_data,
                                EfeSamplerID sampler_id);

    [[nodiscard]]
    EfeSamplerID create_sampler(const Device& device,
                                const SamplerInfo& sampler_info);

    void remove_texture(const Device& device, EfeTextureID texture);
    void remove_sampler(const Device& device, EfeSamplerID sampler);

    bool contains_sampler(EfeSamplerID id);
    bool contains_texture(EfeTextureID id);

    void destroy(const Device& device);

  private:
    DescriptorPool m_descriptor_pool;
    DescriptorSet m_descriptor_set;
    common::GenVec<vk::Sampler> m_samplers{};
    common::GenVec<Texture> m_textures{};
    uint32_t m_texture_limit{};
    uint32_t m_sampler_limit{};
};

} // namespace effect::renderer::vulkan

#endif
