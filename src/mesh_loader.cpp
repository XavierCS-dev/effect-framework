#include "mesh_loader.h"
#include "vertex.h"
#include <algorithm>
#include <fastgltf/core.hpp>
#include <fastgltf/glm_element_traits.hpp>
#include <fastgltf/tools.hpp>
#include <fastgltf/types.hpp>
#include <fastgltf/util.hpp>
#include <filesystem>
#include <memory>
#include <print>

using namespace effect;

MeshAssetDescriptor &MeshAssetDescriptor::set_path(std::string path) {
    this->path = path;
    return *this;
}

void MeshLoader::add_mesh(MeshAssetDescriptor mesh_descriptor) {
    this->mesh_descriptors.push_back(mesh_descriptor);
}

/*
std::vector<std::shared_ptr<MeshAsset>>
MeshLoader::load_first(Engine2D *engine) {
    auto descriptor = mesh_descriptors.front();
    auto file_path = std::filesystem::path{descriptor.path};
    std::println("Loading asset: {}", descriptor.path);
    auto data_buffer = fastgltf::GltfDataBuffer::FromPath(file_path);
    constexpr auto gltf_options = fastgltf::Options::LoadExternalBuffers;
    auto parser = fastgltf::Parser{};
    auto asset = parser.loadGltf(data_buffer.get(), file_path.parent_path(),
                                 gltf_options);
    auto err = asset.error();
    if (err != fastgltf::Error::None) {
        std::println("Failed to load asset {}", descriptor.path);
        std::abort();
    }

    std::vector<std::shared_ptr<MeshAsset>> meshes;

    std::vector<uint32_t> indices;
    std::vector<Vertex> vertices;

    for (auto &mesh : asset.get().meshes) {
        MeshAsset new_mesh{};
        new_mesh.name = mesh.name;

        indices.clear();
        vertices.clear();

        for (auto &&primitive : mesh.primitives) {
            MeshSurface new_surface{};
            new_surface.start_index = static_cast<uint32_t>(indices.size());
            new_surface.count = static_cast<uint32_t>(
                asset.get().accessors[primitive.indicesAccessor.value()].count);
            auto initial_vertex = vertices.size();

            {
                auto index_accessor =
                    asset.get().accessors[primitive.indicesAccessor.value()];
                indices.reserve(indices.size() + index_accessor.count);
                fastgltf::iterateAccessorWithIndex<glm::vec3>(
                    asset.get(), index_accessor,
                    [&](glm::vec3 pos, size_t index) {
                        Vertex vertex{};
                        vertex.position = pos;
                        vertex.normal = {1, 0, 0};
                        vertex.colour = glm::vec4{1.0f};
                        vertex.uv_x = 0;
                        vertex.uv_y = 0;
                        vertices[initial_vertex + index] = vertex;
                    });
            }

            auto normals = primitive.findAttribute("NORMAL");
            if (normals != primitive.attributes.end()) {
                fastgltf::iterateAccessorWithIndex<glm::vec3>(
                    asset.get(),
                    asset.get().accessors[(*normals).accessorIndex],
                    [&](glm::vec3 normal, size_t index) {
                        vertices[initial_vertex + index].normal = normal;
                    });
            }

            auto uv = primitive.findAttribute("TEXCOORD_0");
            if (uv != primitive.attributes.end()) {
                fastgltf::iterateAccessorWithIndex<glm::vec2>(
                    asset.get(), asset.get().accessors[(*uv).accessorIndex],
                    [&](glm::vec2 uv, size_t index) {
                        vertices[initial_vertex + index].uv_x = uv.x;
                        vertices[initial_vertex + index].uv_y = uv.y;
                    });
            }

            auto colours = primitive.findAttribute("COLOR_0");
            if (colours != primitive.attributes.end()) {
                fastgltf::iterateAccessorWithIndex<glm::vec4>(
                    asset.get(),
                    asset.get().accessors[(*colours).accessorIndex],
                    [&](glm::vec4 colour, size_t index) {
                        vertices[initial_vertex + index].colour = colour;
                    });
            }
            new_mesh.surfaces.push_back(new_surface);
        }

        constexpr auto override_colours = true;
        if (override_colours) {
            for (Vertex &vertex : vertices) {
                vertex.colour = glm::vec4{vertex.normal, 1.0f};
            }
        }
        meshes.emplace_back(std::make_shared<MeshAsset>(std::move(new_mesh)));
    }
    return meshes;
}
*/
