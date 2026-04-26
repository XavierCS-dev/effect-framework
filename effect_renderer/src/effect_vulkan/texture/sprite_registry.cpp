#include "effect_common/debug/error.hpp"
#include "effect_common/debug/logger.hpp"
#include "effect_renderer/common.hpp"
#include "effect_renderer/image/image_data.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/texture/sprite_registry.hpp"
#include "effect_vulkan/transfer/transfer_queue.hpp"
#include "stb_image.h"
#include "vulkan/vulkan.hpp"
#include <expected>
#include <format>
#include <string>
#include <utility>

using namespace effect::renderer::vulkan;

std::expected<effect::renderer::SpriteID, effect::common::SpriteError>
SpriteRegistry::register_sprite(const Device& device,
                                std::filesystem::path path, std::string name) {
    auto sprite = Sprite::build({.device = device, .path = path});
    if (!sprite) {
        return std::unexpected(sprite.error());
    }
    auto sprite_id = m_sprite_indices.insert(std::move(sprite.value()));
    auto& sprite_ref = m_sprite_indices.get(sprite_id).value().get();
    auto descriptor_img_info =
        vk::DescriptorImageInfo{}
            .setImageLayout(vk::ImageLayout::eShaderReadOnlyOptimal)
            .setImageView(sprite_ref.image().image_view())
            .setSampler(*m_sampler);
    auto write_descriptor_set =
        vk::WriteDescriptorSet{}
            .setDescriptorType(vk::DescriptorType::eSampledImage)
            .setImageInfo(descriptor_img_info)
            .setDescriptorCount(1)
            .setDstBinding(1)
            .setDstArrayElement(sprite_id.index)
            .setDstSet(m_sprite_set.set);
    device.device().updateDescriptorSets(write_descriptor_set, {});
    m_sprite_ids.insert({name, sprite_id});
    return sprite_id;
}

void SpriteRegistry::load_sprite(const Device& device,
                                 TransferQueue& transfer_queue, SpriteID id) {
    auto sprite_res = m_sprite_indices.get(id);
    if (!sprite_res) {
        effect::log_err(
            std::format(
                "Failed to load sprite id: {}, gen: {}, invalid ID provided",
                id.index, id.generation),
            std::source_location::current(), true);
    }
    auto& sprite = sprite_res.value().get();

    sprite.load(device, transfer_queue);
}

std::expected<void, effect::common::SpriteError>
SpriteRegistry::unload_sprite(const Device& device, std::string sprite) {
    if (m_sprite_ids.contains(sprite)) {
        auto& sprite_id = m_sprite_ids.at(sprite);
        auto& sprite_data = m_sprite_indices.get(sprite_id).value().get();
        sprite_data.destroy(device);
        m_sprite_indices.pop(sprite_id);
        m_sprite_ids.erase(sprite);
        return {};
    }

    return std::unexpected("Sprite does not exist");
}

void SpriteRegistry::destroy(const Device& device) {
    for (auto entry : m_sprite_indices.valid()) {
        entry->entry.destroy(device);
    }
    m_sprite_indices.clear();
    m_sprite_set.destroy(device);
    device.device().destroySampler(*m_sampler);
}
