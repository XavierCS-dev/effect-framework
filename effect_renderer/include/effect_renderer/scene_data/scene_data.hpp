#ifndef EFFECT_RENDERER_SCENE_DATA_HPP
#define EFFECT_RENDERER_SCENE_DATA_HPP

#include "effect_common/util/util_macros.hpp"
#include "effect_renderer/common.h"
#include "effect_renderer/primitives/model_data.hpp"
#include "effect_renderer/primitives/render_instance_data.hpp"
#include "effect_renderer/primitives/uniform_data.hpp"
#include "effect_vulkan/buffers/buffer.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/image/draw_image.h"
#include "effect_vulkan/pipeline/pipeline.h"
#include "effect_vulkan/rendering/material.h"
#include "effect_vulkan/rendering/mesh.h"
#include "effect_vulkan/texture/texture_pool.h"
#include "vulkan/vulkan.hpp"
#include <array>
#include <cstdint>
#include <effect_vulkan/rendering/render_instance.h>
#include <unordered_map>
#include <vulkan/vulkan.hpp>

namespace effect::renderer {

struct SceneDataDesc {
    const Device& device;
    vk::Extent2D target_extent{};
    vk::Format target_format{};
};

class SceneData {
  public:
    GETTER_REF_MUT(vertex_buffer)
    GETTER_REF_MUT(index_buffer)
    GETTER_REF_MUT(target_image)
    GETTER_REF_MUT(pipeline)
    GETTER_REF_MUT(textures)
    GETTER_REF_MUT(materials)
    GETTER_REF_MUT(meshes)

    SceneData(api::vulkan::ManagedBuffer<renderer::Vertex> vertex_buffer,
              api::vulkan::ManagedBuffer<uint32_t> index_buffer,
              api::vulkan::DrawImage target_image,
              api::vulkan::Pipeline pipeline, api::vulkan::TexturePool textures)
        : m_vertex_buffer{std::move(vertex_buffer)},
          m_index_buffer{std::move(index_buffer)},
          m_target_image{std::move(target_image)},
          m_pipeline{std::move(pipeline)}, m_textures{std::move(textures)} {}

    static SceneData build(const SceneDataDesc& desc);

    void insert_mesh(const api::vulkan::Device& device,
                     const api::vulkan::Queue& queue,
                     api::vulkan::DataWriter& data_writer,
                     const renderer::CombinedMesh& model_mesh,
                     EfeMeshID mesh_id);
    EfeMaterialID insert_material(const renderer::CombinedMaterial& material);
    EfeTextureID insert_texture(const api::vulkan::Device& device,
                                const api::vulkan::Queue& queue,
                                api::vulkan::DataWriter& data_writer,
                                const renderer::CombinedImage& image,
                                EfeSamplerID sampler);
    EfeSamplerID insert_sampler(const api::vulkan::Device& device,
                                renderer::CombinedSampler sampler);

    const Mesh& get_mesh(EfeMeshID id);
    const Material& get_material(EfeMaterialID id);

    void remove_mesh(EfeMeshID id);
    void remove_material(EfeMaterialID material);
    void remove_sampler(const api::vulkan::Device& device,
                        EfeSamplerID sampler);
    void remove_texture(const api::vulkan::Device& device,
                        EfeTextureID texture);
    void resize_target_image(const api::vulkan::Device& device, uint32_t width,
                             uint32_t height);

    api::vulkan::UnmanagedBuffer<UniformData>& uniform_buffer(uint64_t frame);

    void destroy(const api::vulkan::Device& device) {
        m_vertex_buffer.destroy(device);
        m_index_buffer.destroy(device);
        m_target_image.destroy(device);
        m_pipeline.destroy(device);
        m_textures.destroy(device);
    }

  private:
    api::vulkan::ManagedBuffer<renderer::Vertex> m_vertex_buffer;
    api::vulkan::ManagedBuffer<uint32_t> m_index_buffer;
    api::vulkan::DrawImage m_target_image;
    api::vulkan::Pipeline m_pipeline;
    api::vulkan::TexturePool m_textures;
    common::GenVec<api::vulkan::Material> m_materials;
    std::unordered_map<EfeMeshID, api::vulkan::Mesh> m_meshes{};
};

} // namespace effect::renderer

#endif
