#ifndef EFFECT_VULKAN_SPRITE_REGISTRY_HPP
#define EFFECT_VULKAN_SPRITE_REGISTRY_HPP

#include "effect_common/debug/error.hpp"
#include "effect_common/gen_vec/gen_vec.hpp"
#include "effect_common/util/id_gen.hpp"
#include "effect_renderer/common.hpp"
#include "effect_renderer/image/image_data.hpp"
#include "effect_vulkan/descriptors/descriptor_pool.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/texture/sprite.hpp"
#include <expected>
#include <filesystem>
#include <string>
#include <unordered_map>
#include <utility>

namespace effect::renderer::vulkan {

struct SpriteRegistryDesc {
    const Device& device;
    DescriptorPool& pool;
};

class SpriteRegistry {
  public:
    DescriptorSet& sprite_set() { return m_sprite_set; }

    explicit SpriteRegistry(DescriptorSet sprite_set)
        : m_sprite_set{std::move(sprite_set)} {}
    SpriteRegistry(const SpriteRegistry&) = delete;
    SpriteRegistry& operator=(const SpriteRegistry&) = delete;
    SpriteRegistry(SpriteRegistry&&) = default;
    SpriteRegistry& operator=(SpriteRegistry&&) = default;
    ~SpriteRegistry() = default;

    std::expected<SpriteID, common::SpriteError>
    load_sprite(const Device& device, std::filesystem::path path,
                std::string name);

    static SpriteRegistry build(SpriteRegistryDesc desc);

    std::expected<void, common::SpriteError> unload_sprite(const Device& device,
                                                           std::string sprite);

    void destroy(const Device& device);

  private:
    std::unordered_map<std::string, SpriteID> m_sprite_ids{};
    common::GenVec<Sprite> m_sprite_indices{};
    DescriptorSet m_sprite_set{};
};

} // namespace effect::renderer::vulkan

#endif
