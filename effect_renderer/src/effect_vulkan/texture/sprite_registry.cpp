#include "effect_common/debug/error.hpp"
#include "effect_common/debug/logger.hpp"
#include "effect_renderer/common.hpp"
#include "effect_renderer/image/image_data.hpp"
#include "effect_vulkan/data/sprite_instance.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/texture/sprite_registry.hpp"
#include "effect_vulkan/transfer/transfer_queue.hpp"
#include "stb_image.h"
#include "vulkan/vulkan.hpp"
#include <array>
#include <expected>
#include <format>
#include <print>
#include <string>
#include <utility>

using namespace effect::renderer::vulkan;

std::expected<effect::renderer::SpriteID, effect::common::SpriteError>
SpriteRegistry::load_sprite(const Device& device, TransferQueue& transfer_queue,
                            std::filesystem::path path, std::string name) {

    auto new_sprite = Sprite::build({.device = device, .path = path});
    if (!new_sprite) {
        return std::unexpected(new_sprite.error());
    }
    auto sprite_id = m_sprite_indices.insert(std::move(new_sprite.value()));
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

    auto sprite_res = m_sprite_indices.get(sprite_id);
    auto& sprite = sprite_res.value().get();

    // TODO: Load sprite uv data into buffer.
    // Problem here is synchronisation, ie if the buffer is still being used
    // somewhere.....
    uint32_t sprite_uv_idx;
    if (m_free_uv_indices.empty()) {
        if (m_current_uv_idx >= m_uv_buffer.item_capacity()) {
            device.device().waitIdle();
            transfer_queue.resize_buffer(
                device, m_uv_buffer, m_current_uv_idx + (m_current_uv_idx / 2));
            transfer_queue.wait_idle(device);
        }
        sprite_uv_idx = m_current_uv_idx;
        m_current_uv_idx += 1;
    } else {
        sprite_uv_idx = m_free_uv_indices.front();
        m_free_uv_indices.pop_front();
    }
    device.device().waitIdle();

    SpriteUV uvs{};

    auto img_width = static_cast<float>(sprite.image().extent().width);
    auto img_height = static_cast<float>(sprite.image().extent().height);

    if (img_height > img_width) {
        auto ratio = img_width / img_height;
        auto offset = (1.0 - ratio) / 2;
        uvs.uv_bl = {offset, 1.0};
        uvs.uv_br = {1.0 - offset, 1.0};
        uvs.uv_tl = {offset, 0.0};
        uvs.uv_tr = {1.0 - offset, 0.0};
    } else {
        auto ratio = img_height / img_width;
        auto offset = (1.0 - ratio) / 2;

        uvs.uv_bl = {0.0, 1.0 - offset};
        uvs.uv_br = {1.0, 1.0 - offset};
        uvs.uv_tl = {0.0, offset};
        uvs.uv_tr = {1.0, offset};
    }

    std::println("x: {} y: {}", uvs.uv_tr.x, uvs.uv_tr.y);
    std::println("x: {} y: {}", uvs.uv_tl.x, uvs.uv_tl.y);
    std::println("x: {} y: {}", uvs.uv_bl.x, uvs.uv_bl.y);
    std::println("x: {} y: {}", uvs.uv_br.x, uvs.uv_br.y);

    std::array<SpriteUV, 1> uv_data = {uvs};
    transfer_queue.transfer<SpriteUV>(device, uv_data, m_uv_buffer,
                                      sprite_uv_idx * sizeof(SpriteUV));
    transfer_queue.wait_idle(device);

    sprite.load(device, transfer_queue, sprite_uv_idx);
    return sprite_id;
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
    m_uv_buffer.destroy(device);
    device.device().destroySampler(*m_sampler);
}
