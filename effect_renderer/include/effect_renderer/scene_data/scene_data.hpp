#ifndef EFFECT_RENDERER_SCENE_DATA_HPP
#define EFFECT_RENDERER_SCENE_DATA_HPP

#include "effect_renderer/common.hpp"
#include "effect_renderer/primitives/model_data.hpp"
#include "effect_renderer/primitives/render_instance_data.hpp"
#include "effect_renderer/primitives/uniform_data.hpp"
#include "effect_renderer/renderer/graphics_handles.hpp"
#include <cstdint>
#include <memory>

// Inadventant exposure will need to be fixed at some point
namespace effect::api::vulkan {
struct RenderContext;
class SceneDataBuilder;
} // namespace effect::api::vulkan

namespace effect::renderer {

class Renderer;
class RendererBuilder;

class SceneData {
  public:
    void flush_transfers(GraphicsHandles& handles, uint64_t frame);

    renderer::MeshID insert_mesh(GraphicsHandles& handles,
                                 const renderer::CombinedMesh& mesh);
    renderer::MaterialID
    insert_material(const renderer::CombinedMaterial& material);
    renderer::TextureID insert_texture(GraphicsHandles& handles,
                                       const renderer::CombinedImage& image,
                                       renderer::SamplerID sampler);
    renderer::SamplerID insert_sampler(GraphicsHandles& handles,
                                       renderer::CombinedSampler sampler);
    renderer::RenderInstanceBlockID
    insert_instances(GraphicsHandles& handles,
                     std::span<renderer::RenderInstanceData> instances,
                     renderer::MeshID mesh, uint64_t current_frame);

    void update_instances(GraphicsHandles& handles,
                          renderer::RenderInstanceBlockID id,
                          std::span<renderer::RenderInstanceData> data,
                          uint64_t current_frame);

    void update_uniforms(GraphicsHandles& handles,
                         const renderer::UniformData& data, uint64_t frame);

    void remove_mesh(renderer::MeshID mesh);
    void remove_material(renderer::MaterialID material);
    void remove_sampler(GraphicsHandles& handles, renderer::SamplerID sampler);
    void remove_texture(GraphicsHandles& handles, renderer::TextureID texture);
    void remove_instance_block(renderer::RenderInstanceBlockID id);

    SceneData(SceneData&&);
    SceneData(const SceneData&) = delete;
    SceneData& operator=(SceneData&&) = delete;
    SceneData& operator=(SceneData&) = delete;
    ~SceneData();

  private:
    class Impl;
    friend Renderer;
    friend RendererBuilder;
    friend effect::api::vulkan::RenderContext;
    friend effect::api::vulkan::SceneDataBuilder;
    SceneData(std::unique_ptr<Impl>);
    std::unique_ptr<Impl> m_impl;
};

} // namespace effect::renderer

#endif
