#include "effect_common/debug/logger.hpp"
#include "effect_renderer/primitives/model_data.hpp"
#include "engine_util/gltf/gltf_loader.hpp"
#include "fastgltf/tools.hpp"
#include "glm/detail/qualifier.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/matrix_transform.hpp"
#include "glm/fwd.hpp"
#include "glm/gtc/quaternion.hpp"
#include <format>
#include <optional>
#include <print>

using namespace effect::engine;

effect::renderer::ModelFilter fastgltf_to_effect(fastgltf::Filter filter) {
    switch (filter) {
    case fastgltf::Filter::Linear:
        return effect::renderer::ModelFilter::eLinear;
    case fastgltf::Filter::Nearest:
        return effect::renderer::ModelFilter::eNearest;
    case fastgltf::Filter::NearestMipMapNearest:
        return effect::renderer::ModelFilter::eNearestMipMapNearest;
    case fastgltf::Filter::NearestMipMapLinear:
        return effect::renderer::ModelFilter::eNearestMipMapLinear;
    case fastgltf::Filter::LinearMipMapNearest:
        return effect::renderer::ModelFilter::eLinearMipMapNearest;
    case fastgltf::Filter::LinearMipMapLinear:
        return effect::renderer::ModelFilter::eLinearMipMapLinear;
    }
    effect::log_err("Invalid filter received", std::source_location::current(),
                    true);
    std::abort();
}

effect::renderer::ModelFilter
get_mip_filter(effect::renderer::ModelFilter filter) {
    switch (filter) {
    case effect::renderer::ModelFilter::eLinearMipMapLinear:
        return effect::renderer::ModelFilter::eLinear;
    case effect::renderer::ModelFilter::eNearestMipMapLinear:
        return effect::renderer::ModelFilter::eLinear;
    case effect::renderer::ModelFilter::eLinearMipMapNearest:
        return effect::renderer::ModelFilter::eNearest;
    case effect::renderer::ModelFilter::eNearestMipMapNearest:
        return effect::renderer::ModelFilter::eNearest;
    case effect::renderer::ModelFilter::eNearest:
        return effect::renderer::ModelFilter::eLinear;
    case effect::renderer::ModelFilter::eLinear:
        return effect::renderer::ModelFilter::eLinear;
    }
    return effect::renderer::ModelFilter::eLinear;
}

void GLTFAssetLoader::destroy() {
    for (auto& image : images) {
        stbi_image_free(image.data.data);
    }
}

void GLTFAssetLoader::m_load_samplers(
    fastgltf::Expected<fastgltf::Asset>& asset) {
    for (auto& asset_sampler : asset->samplers) {
        auto sampler = renderer::ModelSampler{};
        sampler.name = asset_sampler.name;
        sampler.min_filter = fastgltf_to_effect(
            asset_sampler.minFilter.value_or(fastgltf::Filter::Nearest));
        sampler.mag_filter = fastgltf_to_effect(
            asset_sampler.magFilter.value_or(fastgltf::Filter::Nearest));
        sampler.mip_filter = get_mip_filter(sampler.min_filter);
        samplers.push_back(sampler);
    }
    samplers.push_back(renderer::ModelSampler::Default());
    m_defaults.sampler = samplers.size() - 1;
}

void GLTFAssetLoader::m_load_images(fastgltf::Expected<fastgltf::Asset>& asset,
                                    std::string_view asset_path) {
    for (auto& asset_image : asset->images) {
        auto image = renderer::ModelImage{};
        image.name = asset_image.name;
        image.data.channel_byte_size = 1;
        std::visit(
            fastgltf::visitor{
                [](auto&) {
                    effect::log_err("Invalid variant when visit image data",
                                    std::source_location::current(), true);
                },
                [&](fastgltf::sources::Array& array) {
                    image.data.data = stbi_load_from_memory(
                        reinterpret_cast<const unsigned char*>(
                            array.bytes.data()),
                        static_cast<int>(array.bytes.size()), &image.data.width,
                        &image.data.height, &image.data.channels, 4);
                    image.data.channels = 4;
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
                            [&](fastgltf::sources::Array& arr) {
                                image.data.data = stbi_load_from_memory(
                                    reinterpret_cast<const unsigned char*>(
                                        arr.bytes.data() + view.byteOffset),
                                    static_cast<int>(arr.bytes.size_bytes()),
                                    &image.data.width, &image.data.height,
                                    &image.data.channels, 4);
                            },
                            [&](fastgltf::sources::Vector& vector) {
                                image.data.data = stbi_load_from_memory(
                                    reinterpret_cast<const unsigned char*>(
                                        vector.bytes.data()),
                                    static_cast<int>(vector.bytes.size()),
                                    &image.data.width, &image.data.height,
                                    &image.data.channels, 4);
                            }},
                        buffer.data);
                },
                [&](fastgltf::sources::Vector& vector) {
                    image.data.data = stbi_load_from_memory(
                        reinterpret_cast<const unsigned char*>(
                            vector.bytes.data()),
                        static_cast<int>(vector.bytes.size()),
                        &image.data.width, &image.data.height,
                        &image.data.channels, 4);
                },
                [&](fastgltf::sources::URI& path) {
                    if (path.fileByteOffset != 0) {
                        effect::log_err(
                            std::format("Resource with offsets not supported, "
                                        "offending image and asset: {}\n{}",
                                        path.uri.string(), asset_path),
                            std::source_location::current(), true);
                    }
                    if (!path.uri.isLocalPath()) {
                        effect::log_err(
                            std::format("Non local asset paths not supported, "
                                        "offending image and asset: {}\n{}",
                                        path.uri.string(), asset_path),
                            std::source_location::current(), true);
                    }
                    image.data.data =
                        stbi_load(path.uri.c_str(), &image.data.width,
                                  &image.data.height, &image.data.channels, 4);
                }},
            asset_image.data);
        images.push_back(image);
    }
    images.push_back(renderer::ModelImage::Default());
    m_defaults.image = images.size() - 1;
}

void GLTFAssetLoader::m_load_textures(
    fastgltf::Expected<fastgltf::Asset>& asset) {
    for (auto& asset_texture : asset->textures) {
        auto texture = renderer::ModelTexture{};
        texture.name = asset_texture.name;
        texture.image_index =
            asset_texture.imageIndex.value_or(m_defaults.image.value());
        texture.sampler_index =
            asset_texture.samplerIndex.value_or(m_defaults.sampler.value());
        textures.push_back(texture);
    }
    textures.push_back(renderer::ModelTexture::Default(
        m_defaults.image.value(), m_defaults.sampler.value()));
    m_defaults.texture = textures.size() - 1;
}

void GLTFAssetLoader::m_load_materials(
    fastgltf::Expected<fastgltf::Asset>& asset) {
    for (auto& asset_material : asset->materials) {
        auto material = renderer::ModelMaterial{};
        material.name = asset_material.name;
        material.metallic = asset_material.pbrData.metallicFactor;
        material.roughness = asset_material.pbrData.roughnessFactor;
        material.texture_index =
            asset_material.pbrData.baseColorTexture
                .and_then([](fastgltf::TextureInfo& info) {
                    return std::make_optional(info.textureIndex);
                })
                .value_or(m_defaults.texture.value());

        materials.push_back(material);
    }
    materials.push_back(
        renderer::ModelMaterial::Default(m_defaults.texture.value()));
    m_defaults.material = materials.size() - 1;
}

void GLTFAssetLoader::m_load_meshes(fastgltf::Expected<fastgltf::Asset>& asset,
                                    std::string_view asset_path) {
    for (auto& asset_mesh : asset->meshes) {
        auto mesh = renderer::ModelMesh{};
        mesh.name = asset_mesh.name;
        mesh.primitives.reserve(asset_mesh.primitives.size());
        for (auto& asset_primitive : asset_mesh.primitives) {
            auto primitive = renderer::ModelPrimitive{};
            primitive.material_index = asset_primitive.materialIndex.value_or(
                m_defaults.material.value());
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
            auto find_position = asset_primitive.findAttribute("POSITION");
            auto& position_accessor =
                asset->accessors[find_position->accessorIndex];
            primitive.vertices =
                std::vector(position_accessor.count, renderer::ModelVertex{});
            if (!position_accessor.bufferViewIndex.has_value()) {
                effect::log_err(
                    std::format("Couldn't find vertices for {}, for {}",
                                asset_mesh.name, asset_path),
                    std::source_location::current(), true);
            }
            fastgltf::iterateAccessorWithIndex<glm::vec3>(
                asset.get(), position_accessor,
                [&](glm::vec3 pos, uint32_t index) {
                    primitive.vertices[index].position = pos;
                    primitive.vertices[index].position.z *= -1.0f;
                });

            auto find_normal = asset_primitive.findAttribute("NORMAL");
            auto& normal_accessor =
                asset->accessors[find_normal->accessorIndex];
            if (!normal_accessor.bufferViewIndex.has_value()) {
                effect::log_err(
                    std::format("Couldn't find normals for {}, for {}",
                                asset_mesh.name, asset_path),
                    std::source_location::current(), true);
            }
            fastgltf::iterateAccessorWithIndex<glm::vec3>(
                asset.get(), normal_accessor,
                [&](glm::vec3 normal, uint32_t index) {
                    primitive.vertices[index].normal = normal;
                    primitive.vertices[index].normal.z *= -1.0f;
                });

            // load UV
            if (asset_primitive.materialIndex.has_value()) {
                auto& material = asset->materials[primitive.material_index];
                if (!material.pbrData.baseColorTexture.has_value()) {
                    for (auto& vertex : primitive.vertices) {
                        vertex.uv = {1.0, 1.0};
                    }
                } else {
                    auto find_coord = asset_primitive.findAttribute(std::format(
                        "TEXCOORD_{}", material.pbrData.baseColorTexture.value()
                                           .texCoordIndex));
                    auto& coord_accessor =
                        asset->accessors[find_coord->accessorIndex];
                    fastgltf::iterateAccessorWithIndex<glm::vec2>(
                        asset.get(), coord_accessor,
                        [&](glm::vec2 uv, uint32_t index) {
                            primitive.vertices[index].uv = uv;
                        });
                }
            } else {
                for (auto& vertex : primitive.vertices) {
                    vertex.uv = {1.0, 1.0};
                }
            }
            mesh.primitives.push_back(primitive);
        }
        meshes.push_back(mesh);
    }
}

void GLTFAssetLoader::m_load_nodes(fastgltf::Expected<fastgltf::Asset>& asset) {
    // TODO: only deals with mesh type nodes currently!
    for (auto& asset_node : asset->nodes) {
        auto node = renderer::ModelNode{};
        if (auto mesh_idx = asset_node.meshIndex) {
            node.mesh_index = *mesh_idx;
        } else {
            effect::log_err("Node mesh nodes unsupported",
                            std::source_location::current(), true);
        }
        std::visit(
            fastgltf::visitor{
                [&](fastgltf::TRS& trs) {
                    auto transform = glm::identity<glm::mat4>();
                    transform =
                        glm::scale(transform, {trs.scale.x(), trs.scale.y(),
                                               trs.scale.z()});
                    transform = glm::mat4_cast(glm::quat{
                                    trs.rotation.w(), trs.rotation.x(),
                                    trs.rotation.y(), trs.rotation.z()}) *
                                transform;
                    transform = glm::translate(
                        transform, {trs.translation.x(), trs.translation.y(),
                                    trs.translation.z()});
                    node.transform = transform;
                },
                [&](fastgltf::math::fmat4x4& transform) {
                    node.transform = glm::mat4{};
                    for (auto i = 0; i < 4; ++i) {
                        for (auto j = 0; j < 4; ++j) {
                            node.transform[i][j] = transform.col(i)[j];
                        }
                    }
                }},
            asset_node.transform);
        nodes.push_back(node);
    }
}

void GLTFAssetLoader::m_load_data(std::filesystem::path asset_path) {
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
        if (asset.error() == fastgltf::Error::InvalidPath) {
            std::println("Here");
        }
        effect::log_err(std::format("Failed to load gltf as asset {}: {}",
                                    asset_path.string(),
                                    static_cast<uint32_t>(asset.error())),
                        std::source_location::current(), true);
    }

    m_load_samplers(asset);
    m_load_images(asset, asset_path.c_str());
    m_load_textures(asset);
    m_load_materials(asset);
    m_load_meshes(asset, asset_path.c_str());
    m_load_nodes(asset);
}
