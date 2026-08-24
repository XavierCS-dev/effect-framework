#include "effect_common/debug/error.hpp"
#include "effect_renderer/common.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/texture/sprite_registry.hpp"
#include "effect_vulkan/transfer/transfer_queue.hpp"
#include "stb_image.h"
#include "vulkan/vulkan.hpp"
#include <expected>
#include <string>
#include <utility>

using namespace effect::renderer::vulkan;

std::expected<effect::renderer::SpriteID, effect::common::SpriteError>
SpriteRegistry::load_sprite(const Device& device, TransferQueue& transfer_queue,
                            GPUResources& gpu_resources,
                            std::filesystem::path path, std::string name) {

    auto new_sprite = Sprite::build(gpu_resources, {.path = path});
    if (!new_sprite) {
        return std::unexpected(new_sprite.error());
    }
    auto sprite_id = m_sprite_indices.insert(std::move(new_sprite.value()));
    auto& sprite_ref = m_sprite_indices.get(sprite_id).value();
    auto& sampler = gpu_resources.get(m_sampler).value();
    device.update_descriptor_sets(
        m_sprite_set,
        {.type = vk::DescriptorType::eSampledImage,
         .binding = 1,
         .array_element = sprite_id.index,
         .image_layout = vk::ImageLayout::eShaderReadOnlyOptimal,
         .image_view = gpu_resources.get(sprite_ref.image()).value().image_view,
         .sampler = sampler.sampler});

    m_sprite_ids.insert({name, sprite_id});

    auto sprite_res = m_sprite_indices.get(sprite_id);
    auto& sprite = sprite_res.value();

    // TODO: Is this needed?
    transfer_queue.wait_idle(device);

    sprite.load(device, gpu_resources, transfer_queue);
    return sprite_id;
}

std::expected<void, effect::common::SpriteError>
SpriteRegistry::unload_sprite(std::string sprite) {
    if (m_sprite_ids.contains(sprite)) {
        auto& sprite_id = m_sprite_ids.at(sprite);
        auto& sprite_data = m_sprite_indices.get(sprite_id).value();
        sprite_data.destroy();
        m_sprite_indices.pop(sprite_id);
        m_sprite_ids.erase(sprite);
        return {};
    }

    return std::unexpected("Sprite does not exist");
}

effect::renderer::Dimensions2D SpriteRegistry::sprite_size_pixels(SpriteID id) {
    auto& sprite = m_sprite_indices.get(id).value();
    auto dims = sprite.extent();
    return Dimensions2D{.width = dims.width, .height = dims.height};
}

effect::renderer::Size2D
SpriteRegistry::sprite_size(SpriteID id, Size2D relative_window_dimensions,
                            vk::Extent2D pixel_window_dimensions,
                            float resolution_scale, float sprite_scale) {
    auto sprite_pixels = sprite_size_pixels(id);
    float sprite_pixels_width = sprite_pixels.width *
                                relative_window_dimensions.width *
                                resolution_scale * sprite_scale;
    float sprite_pixels_height = sprite_pixels.height *
                                 relative_window_dimensions.height *
                                 resolution_scale * sprite_scale;
    return Size2D{.width = (static_cast<float>(sprite_pixels_width)) /
                           pixel_window_dimensions.width,
                  .height = (static_cast<float>(sprite_pixels_height)) /
                            pixel_window_dimensions.height};
}

void SpriteRegistry::destroy(const Device& device) {
    for (auto [idx, entry] : m_sprite_indices) {
        entry.destroy();
    }
    m_sprite_indices.clear();
    device.destroy_descriptor_set(m_sprite_set);
    device.destroy_descriptor_set_layout(m_sprite_set_layout);
}
