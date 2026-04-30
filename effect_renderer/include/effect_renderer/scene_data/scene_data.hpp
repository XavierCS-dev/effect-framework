#ifndef EFFECT_RENDERER_SCENE_DATA_HPP
#define EFFECT_RENDERER_SCENE_DATA_HPP

/* #include "effect_common/util/util_macros.hpp"
#include "effect_renderer/common.hpp"
#include "effect_renderer/primitives/model_data.hpp"
#include "effect_renderer/primitives/render_instance_data.hpp"
#include "effect_renderer/primitives/uniform_data.hpp"
#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/image/draw_image.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include "effect_vulkan/queue/queue.hpp"
#include "effect_vulkan/rendering/material.hpp"
#include "effect_vulkan/rendering/mesh.hpp"
#include "effect_vulkan/texture/texture_pool.hpp"
#include "vulkan/vulkan.hpp"
#include <array>
#include <cstdint>
#include <effect_vulkan/rendering/render_instance.hpp>
#include <unordered_map>
#include <vulkan/vulkan.hpp>

namespace effect::renderer {

struct SceneDataDesc {
    const vulkan::Device& device;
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

    SceneData(vulkan::ManagedBuffer<renderer::Vertex> vertex_buffer,
              vulkan::ManagedBuffer<uint32_t> index_buffer,
              vulkan::DrawImage target_image, vulkan::Pipeline pipeline,
              vulkan::TexturePool textures)
        : m_vertex_buffer{std::move(vertex_buffer)},
          m_index_buffer{std::move(index_buffer)},
          m_target_image{std::move(target_image)},
          m_pipeline{std::move(pipeline)}, m_textures{std::move(textures)} {}

    static SceneData build(const SceneDataDesc& desc);

    void insert_mesh(const vulkan::Device& device, const vulkan::Queue& queue,
                     vulkan::DataWriter& data_writer,
                     const renderer::CombinedMesh& model_mesh,
                     EfeMeshID mesh_id);
    EfeMaterialID insert_material(const renderer::CombinedMaterial& material);
    EfeTextureID insert_texture(const vulkan::Device& device,
                                const vulkan::Queue& queue,
                                vulkan::DataWriter& data_writer,
                                const renderer::CombinedImage& image,
                                EfeSamplerID sampler);
    EfeSamplerID insert_sampler(const vulkan::Device& device,
                                renderer::CombinedSampler sampler);

    const Mesh& get_mesh(EfeMeshID id);
    const Material& get_material(EfeMaterialID id);

    void remove_mesh(EfeMeshID id);
    void remove_material(EfeMaterialID material);
    void remove_sampler(const vulkan::Device& device, EfeSamplerID sampler);
    void remove_texture(const vulkan::Device& device, EfeTextureID texture);
    void resize_target_image(const vulkan::Device& device, uint32_t width,
                             uint32_t height);

    vulkan::UnmanagedBuffer<UniformData>& uniform_buffer(uint64_t frame);

    void destroy(const vulkan::Device& device) {
        m_vertex_buffer.destroy(device);
        m_index_buffer.destroy(device);
        m_target_image.destroy(device);
        m_pipeline.destroy(device);
        m_textures.destroy(device);
    }

  private:
    vulkan::ManagedBuffer<renderer::Vertex> m_vertex_buffer;
    vulkan::ManagedBuffer<uint32_t> m_index_buffer;
    vulkan::DrawImage m_target_image;
    vulkan::Pipeline m_pipeline;
    vulkan::TexturePool m_textures;
    common::GenVec<vulkan::Material> m_materials;
    std::unordered_map<EfeMeshID, vulkan::Mesh> m_meshes{};
};

} // namespace effect::renderer */

#endif
