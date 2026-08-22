#ifndef EFFECT_VULKAN_SPRITE_REGISTRY_HPP
#define EFFECT_VULKAN_SPRITE_REGISTRY_HPP

#include "effect_common/debug/error.hpp"
#include "effect_common/gen_vec/gen_vec.hpp"
#include "effect_common/raii/unique.hpp"
#include "effect_common/util/id_gen.hpp"
#include "effect_renderer/common.hpp"
#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/data/sprite_instance.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/texture/sprite.hpp"
#include "effect_vulkan/transfer/transfer_queue.hpp"
#include "vulkan/vulkan.hpp"
#include <deque>
#include <effect_renderer/image/image_data.hpp>
#include <expected>
#include <filesystem>
#include <string>
#include <unordered_map>
#include <utility>

namespace effect::renderer::vulkan {

struct SpriteRegistryDesc {
    vk::Filter filter;
};

class SpriteRegistry {
  public:
    DescriptorSet& sprite_set() { return m_sprite_set; }
    DescriptorSetLayout& sprite_set_layout() { return m_sprite_set_layout; }
    Sprite& sprite(SpriteID id) { return m_sprite_indices.get(id).value(); }
    bool contains(SpriteID id) { return m_sprite_indices.contains(id); }

    SpriteRegistry(DescriptorSet sprite_set,
                   DescriptorSetLayout sprite_set_layout, SamplerID sampler)
        : m_sprite_set{std::move(sprite_set)},
          m_sprite_set_layout{sprite_set_layout},
          m_sampler{std::move(sampler)} {}
    SpriteRegistry(const SpriteRegistry&) = delete;
    SpriteRegistry& operator=(const SpriteRegistry&) = delete;
    SpriteRegistry(SpriteRegistry&&) = default;
    SpriteRegistry& operator=(SpriteRegistry&&) = default;
    ~SpriteRegistry() = default;

    static SpriteRegistry build(const Device& device, GPUResources& resources,
                                SpriteRegistryDesc desc);

    /// The sprite ID index is both the texture ID and the UV data offset
    std::expected<SpriteID, common::SpriteError>
    load_sprite(const Device& device, TransferQueue& transfer_queue,
                GPUResources& gpu_resources, std::filesystem::path path,
                std::string name);

    // TODO: Separate into unload and unregister
    std::expected<void, common::SpriteError> unload_sprite(std::string sprite);

    Dimensions2D sprite_size_pixels(SpriteID id);
    Size2D sprite_size(SpriteID id, Size2D relative_window_dimensions,
                       vk::Extent2D pixel_window_dimensions,
                       float resolution_scale, float sprite_scale);

    void destroy(const Device& device);

  private:
    std::unordered_map<std::string, SpriteID> m_sprite_ids{};
    common::GenVec<Sprite> m_sprite_indices{};
    DescriptorSet m_sprite_set{};
    DescriptorSetLayout m_sprite_set_layout{};
    SamplerID m_sampler{};
};

} // namespace effect::renderer::vulkan

#endif
