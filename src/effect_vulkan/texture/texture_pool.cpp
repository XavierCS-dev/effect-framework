#include "effect/debug/logger.h"
#include "effect/image/image_data.h"
#include "effect_vulkan/common.h"
#include "effect_vulkan/texture/sampler.h"
#include "effect_vulkan/texture/texture_builder.h"
#include "effect_vulkan/texture/texture_pool.h"
#include "effect_vulkan/transfer/data_writer.h"
#include <algorithm>
#include <format>
#include <print>
#include <utility>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

void TexturePool::destroy(const Device& device) {
    for (auto& sampler : m_samplers) {
        device.device().destroySampler(sampler);
    }
    for (auto& texture : m_textures) {
        texture.image.destroy(device);
    }
    m_descriptor_pool.destroy(device);
    device.device().destroyDescriptorSetLayout(m_descriptor_set.layout);
}

SamplerID TexturePool::create_sampler(const Device& device,
                                      const SamplerInfo& info) {
    auto sampler_info =
        vk::SamplerCreateInfo{}
            .setMagFilter(info.mag_filter)
            .setMinFilter(info.min_filter)
            .setMipmapMode(vk::SamplerMipmapMode::eNearest)
            .setAddressModeU(vk::SamplerAddressMode::eClampToEdge)
            .setAddressModeV(vk::SamplerAddressMode::eClampToEdge)
            .setAddressModeW(vk::SamplerAddressMode::eClampToEdge)
            .setMipLodBias(0)
            .setAnisotropyEnable(true)
            .setMaxAnisotropy(16.0)
            .setCompareEnable(false)
            .setCompareOp(vk::CompareOp::eNever)
            .setMinLod(0)
            .setMaxLod(0)
            .setBorderColor(vk::BorderColor::eFloatOpaqueBlack)
            .setUnnormalizedCoordinates(false);
    auto sampler = device.device().createSampler(sampler_info);
    auto id = next_sampler_id();

    auto img_info = vk::DescriptorImageInfo{}.setSampler(sampler);
    auto sampler_desc_write =
        vk::WriteDescriptorSet{}
            .setDstBinding(1)
            .setDstSet(m_descriptor_set.set)
            .setDstArrayElement(id)
            .setDescriptorCount(1)
            .setDescriptorType(vk::DescriptorType::eSampler)
            .setImageInfo(img_info);
    device.device().updateDescriptorSets(sampler_desc_write, {});

    if (id >= m_samplers.size()) {
        m_samplers.emplace_back(sampler);
    } else {
        m_samplers[id] = sampler;
    }
    return id;
}

const Texture& TexturePool::create_texture(const Device& device,
                                           const Queue& queue,
                                           DataWriter& writer,
                                           const ImageData& img_data,
                                           SamplerID sampler_id) {
    if (sampler_id >= m_samplers.size() ||
        std::find(m_free_samplers.begin(), m_free_samplers.end(), sampler_id) !=
            m_free_samplers.end()) {
        effect::log_err(
            std::format(
                "Supplied invalid SamplerID: {} when creating a texture!",
                sampler_id),
            std::source_location::current(), true);
    }

    [[unlikely]]
    if (img_data.channels != 4 || img_data.channel_byte_size != 1) {
        std::println("{}", img_data.channels);
        effect::log_err("Only 4 channel 1 byte textures are supported!",
                        std::source_location::current(), true);
    }
    auto texture =
        TextureBuilder{}
            .set_extent(vk::Extent2D{static_cast<uint32_t>(img_data.width),
                                     static_cast<uint32_t>(img_data.height)})
            .set_format(vk::Format::eR8G8B8A8Srgb)
            .set_sampler(sampler_id)
            .build(device);

    texture.id = next_texture_id();
    auto id = texture.id;
    writer.write_image_packed(device, texture, img_data, queue,
                              vk::ImageLayout::eShaderReadOnlyOptimal);

    auto tex_img_info =
        vk::DescriptorImageInfo{}
            .setImageLayout(vk::ImageLayout::eShaderReadOnlyOptimal)
            .setImageView(texture.image.image_view());

    auto tex_desc_write =
        vk::WriteDescriptorSet{}
            .setDstBinding(2)
            .setDstSet(m_descriptor_set.set)
            .setDstArrayElement(id)
            .setDescriptorCount(1)
            .setDescriptorType(vk::DescriptorType::eSampledImage)
            .setImageInfo(tex_img_info);
    device.device().updateDescriptorSets(tex_desc_write, {});

    if (id >= m_textures.size()) {
        m_textures.emplace_back(std::move(texture));
    } else {
        m_textures[id] = std::move(texture);
    }
    return m_textures.at(id);
}

void TexturePool::remove_texture(TextureID id, const Device& device) {
    if (id >= m_textures.size() ||
        std::find(m_free_textures.begin(), m_free_textures.end(), id) !=
            m_free_textures.end()) {
        effect::log_err(
            std::format(
                "Supplied invalid TextureID: {} when removing a sampler", id),
            std::source_location::current(), true);
    }
    auto& tex = m_textures[id];
    tex.image.destroy(device);
    m_free_textures.emplace_back(id);
}

void TexturePool::remove_sampler(SamplerID id, const Device& device) {
    if (id >= m_samplers.size() ||
        std::find(m_free_samplers.begin(), m_free_samplers.end(), id) !=
            m_free_samplers.end()) {
        effect::log_err(
            std::format(
                "Supplied invalid SamplerID: {} when removing a sampler", id),
            std::source_location::current(), true);
    }
    auto& sampler = m_samplers[id];
    device.device().destroySampler(sampler);
    m_free_samplers.push_back(id);
}

TextureID TexturePool::next_texture_id() {
    TextureID id;
    if (m_free_textures.size() > 0) {
        id = m_free_textures.back();
        m_free_textures.pop_back();
    } else {
        id = ++m_current_texture_id;
    }
    return id;
}

SamplerID TexturePool::next_sampler_id() {
    SamplerID id;
    if (m_free_samplers.size() > 0) {
        id = m_free_samplers.back();
        m_free_samplers.pop_back();
    } else {
        id = ++m_current_texture_id;
    }
    return id;
}
