#include "effect_renderer/common.h"
#include "effect_renderer/image/image_data.hpp"
#include "effect_vulkan/texture/sampler.h"
#include "effect_vulkan/texture/texture_builder.h"
#include "effect_vulkan/texture/texture_pool.h"
#include "effect_vulkan/transfer/data_writer.h"
#include <format>
#include <print>
#include <utility>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect::api::vulkan;

void TexturePool::destroy(const Device& device) {
    for (auto& sampler : m_samplers.valid()) {
        if (sampler) {
            device.device().destroySampler(sampler->entry);
        }
    }
    m_samplers.clear();
    for (auto& texture : m_textures.valid()) {
        if (texture) {
            texture->entry.image.destroy(device);
        }
    }
    m_textures.clear();
    m_descriptor_pool.destroy(device);
    device.device().destroyDescriptorSetLayout(m_descriptor_set.layout);
}

EfeSamplerID TexturePool::create_sampler(const Device& device,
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
            .setAnisotropyEnable(false) // enable if gpu supports
            .setMaxAnisotropy(1.0)      // max level up to 16
            .setCompareEnable(false)
            .setCompareOp(vk::CompareOp::eNever)
            .setMinLod(0)
            .setMaxLod(0)
            .setBorderColor(vk::BorderColor::eFloatOpaqueBlack)
            .setUnnormalizedCoordinates(false);
    auto sampler = device.device().createSampler(sampler_info);
    auto id = m_samplers.insert(sampler);

    auto img_info = vk::DescriptorImageInfo{}.setSampler(sampler);
    auto sampler_desc_write =
        vk::WriteDescriptorSet{}
            .setDstBinding(0)
            .setDstSet(m_descriptor_set.set)
            .setDstArrayElement(id.index)
            .setDescriptorCount(1)
            .setDescriptorType(vk::DescriptorType::eSampler)
            .setImageInfo(img_info);
    device.device().updateDescriptorSets(sampler_desc_write, {});
    return id;
}

EfeTextureID TexturePool::create_texture(const Device& device,
                                         const Queue& queue, DataWriter& writer,
                                         const renderer::ImageData& img_data,
                                         EfeSamplerID sampler_id) {
    if (!m_samplers.contains(sampler_id)) {
        effect::log_err(std::format("Supplied invalid SamplerID: idx: {} gen: "
                                    "{} when creating a texture!",
                                    sampler_id.index, sampler_id.generation),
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

    auto id = m_textures.insert(std::move(texture));
    auto& texture_ref = m_textures.get(id).value().get();
    writer.write_image_packed(device, texture_ref, img_data, queue,
                              vk::ImageLayout::eShaderReadOnlyOptimal);

    auto tex_img_info =
        vk::DescriptorImageInfo{}
            .setImageLayout(vk::ImageLayout::eShaderReadOnlyOptimal)
            .setImageView(texture_ref.image.image_view());

    auto tex_desc_write =
        vk::WriteDescriptorSet{}
            .setDstBinding(1)
            .setDstSet(m_descriptor_set.set)
            .setDstArrayElement(id.index)
            .setDescriptorCount(1)
            .setDescriptorType(vk::DescriptorType::eSampledImage)
            .setImageInfo(tex_img_info);
    device.device().updateDescriptorSets(tex_desc_write, {});
    return id;
}

void TexturePool::remove_texture(const Device& device, EfeTextureID id) {
    if (!m_textures.contains(id)) {
        effect::log_err(std::format("Supplied invalid TextureID: idx: {} gen: "
                                    "{} when removing a sampler",
                                    id.index, id.generation),
                        std::source_location::current(), true);
    }
    auto tex = m_textures.pop(id).value();
    tex.image.destroy(device);
}

void TexturePool::remove_sampler(const Device& device, EfeSamplerID id) {
    if (!m_samplers.contains(id)) {
        effect::log_err(std::format("Supplied invalid SamplerID: idx: {} gen: "
                                    "{} when removing a sampler",
                                    id.index, id.generation),
                        std::source_location::current(), true);
    }
    auto sampler = m_samplers.pop(id).value();
    device.device().destroySampler(sampler);
}

bool TexturePool::contains_sampler(EfeSamplerID id) {
    return m_samplers.contains(id);
}
bool TexturePool::contains_texture(EfeTextureID id) {
    return m_textures.contains(id);
}
