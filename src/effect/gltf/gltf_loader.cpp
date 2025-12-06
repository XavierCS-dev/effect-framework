#include "effect/debug/logger.h"
#include "effect/image/image_data.h"
#include "fastgltf/core.hpp"
#include "fastgltf/glm_element_traits.hpp"
#include "fastgltf/tools.hpp"
#include "fastgltf/types.hpp"
#include "gltf_loader.h"
#include "stb_image.h"
#include <chrono>
#include <filesystem>
#include <format>
#include <optional>
#include <variant>

using namespace effect;

void GLTFLoader::load_data(std::filesystem::path asset_path) {
    auto data = fastgltf::GltfDataBuffer::FromPath(asset_path);
    if (data.error() != fastgltf::Error::None) {
        effect::log_err(
            std::format("Failed to load gltf {}", asset_path.string()),
            std::source_location::current(), true);
    }

    auto parser = fastgltf::Parser{};
    auto asset = parser.loadGltf(data.get(), asset_path.parent_path(),
                                 fastgltf::Options::LoadExternalBuffers |
                                     fastgltf::Options::LoadExternalImages);
    if (asset.error() != fastgltf::Error::None) {
        effect::log_err(
            std::format("Failed to load gltf as asset {}", asset_path.string()),
            std::source_location::current(), true);
    }

    for (auto& asset_sampler : asset->samplers) {
        auto sampler = GLTFSampler{};
        sampler.min_filter =
            asset_sampler.minFilter.value_or(fastgltf::Filter::Nearest);
        sampler.mag_filter =
            asset_sampler.magFilter.value_or(fastgltf::Filter::Nearest);
    }

    for (auto& asset_image : asset->images) {
        auto image_data = ImageData{};
        image_data.channel_byte_size = 1;
        std::visit(
            fastgltf::visitor{
                [](auto&) {
                    effect::log_err("Invalid variant when visit image data",
                                    std::source_location::current(), true);
                },
                [&](fastgltf::sources::BufferView& buffer_view) {
                    auto& view =
                        asset->bufferViews[buffer_view.bufferViewIndex];
                    auto& buffer = asset->buffers[view.bufferIndex];
                    std::visit(
                        fastgltf::visitor{
                            [](auto&) {
                                effect::log_err(
                                    "Invalid variant when visit image data",
                                    std::source_location::current(), true);
                            },
                            [&](fastgltf::sources::Vector& vector) {
                                image_data.data = stbi_load_from_memory(
                                    reinterpret_cast<const unsigned char*>(
                                        vector.bytes.data()),
                                    static_cast<int>(vector.bytes.size()),
                                    &image_data.width, &image_data.height,
                                    &image_data.channels, 4);
                                images.push_back(image_data);
                            }},
                        buffer.data);
                },
                [&](fastgltf::sources::Vector& vector) {
                    image_data.data = stbi_load_from_memory(
                        reinterpret_cast<const unsigned char*>(
                            vector.bytes.data()),
                        static_cast<int>(vector.bytes.size()),
                        &image_data.width, &image_data.height,
                        &image_data.channels, 4);
                    images.push_back(image_data);
                },
                [&](fastgltf::sources::URI& path) {
                    if (path.fileByteOffset != 0) {
                        effect::log_err(
                            std::format("Resource with offsets not supported, "
                                        "offending image and asset: {}\n{}",
                                        path.uri.string(), asset_path.string()),
                            std::source_location::current(), true);
                    }
                    if (!path.uri.isLocalPath()) {
                        effect::log_err(
                            std::format("Non local asset paths not supported, "
                                        "offending image and asset: {}\n{}",
                                        path.uri.string(), asset_path.string()),
                            std::source_location::current(), true);
                    }
                    image_data.data =
                        stbi_load(path.uri.c_str(), &image_data.width,
                                  &image_data.height, &image_data.channels, 4);
                    images.push_back(image_data);
                }},
            asset_image.data);
    }

    for (auto& asset_texture : asset->textures) {
        auto texture = GLTFTexture{};
        texture.image_index = asset_texture.imageIndex;
        texture.sampler_index = asset_texture.samplerIndex;
    }

    for (auto& asset_material : asset->materials) {
        auto material = GLTFMaterial{};
        material.metallic = asset_material.pbrData.metallicFactor;
        material.roughness = asset_material.pbrData.roughnessFactor;
        material.texture_index =
            asset_material.pbrData.baseColorTexture.and_then(
                [](fastgltf::TextureInfo& info) {
                    return std::make_optional(info.textureIndex);
                });

        materials.push_back(material);
    }

    for (auto& asset_mesh : asset->meshes) {
        auto mesh = GLTFMesh{};
        mesh.primitives.reserve(asset_mesh.primitives.size());
        for (auto& asset_primitive : asset_mesh.primitives) {
            auto primitive = GLTFPrimitive{};
            primitive.material_index = asset_primitive.materialIndex;
            if (asset_primitive.indicesAccessor.has_value()) {
                auto& accessor =
                    asset->accessors[asset_primitive.indicesAccessor.value()];
                primitive.indices.reserve(accessor.count);
                for (auto index : fastgltf::iterateAccessor<std::uint32_t>(
                         asset.get(), accessor)) {
                    primitive.indices.push_back(index);
                }
            }
            // Get the vertices..and the correct UV coordinates..requires
            // looking at the material index
            // TODO: load position
            auto find_position = asset_primitive.findAttribute("POSITION");
            auto& position_accessor =
                asset->accessors[find_position->accessorIndex];
            primitive.vertices =
                std::move(std::vector(position_accessor.count, GLTFVertex{}));
            if (!position_accessor.bufferViewIndex.has_value()) {
                effect::log_err(
                    std::format("Couldn't find vertices for {}, for {}",
                                asset_mesh.name, asset_path.c_str()),
                    std::source_location::current(), true);
            }
            fastgltf::iterateAccessorWithIndex<glm::vec3>(
                asset.get(), position_accessor,
                [&](glm::vec3 pos, uint32_t index) {
                    primitive.vertices[index].position = pos;
                });

            // TODO: load normal

            // TODO: load UV
            if (primitive.material_index.has_value()) {
            }

            mesh.primitives.push_back(primitive);
        }
    }
}

void GLTFLoader::load_nodes() {}
