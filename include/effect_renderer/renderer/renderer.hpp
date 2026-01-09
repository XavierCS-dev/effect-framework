#ifndef EFFECT_RENDERER_RENDERER_HPP
#define EFFECT_RENDERER_RENDERER_HPP

#include <effect_renderer/common.hpp>
#include <effect_renderer/primitives/camera.hpp>
#include <effect_renderer/primitives/model_data.hpp>
#include <effect_renderer/primitives/render_instance_data.hpp>
#include <effect_renderer/primitives/render_node.hpp>
#include <effect_renderer/util/util_macros.hpp>
#include <span>

namespace effect::renderer {
class Renderer {
  public:
    GETTER_REF_MUT(scene_data)
    GETTER_REF_MUT(device)
    GETTER_REF_MUT(queue)
    GETTER_REF_MUT(data_writer)
    GETTER_REF_MUT(instance)
    GETTER_EMBEDDED(swapchain, surface)

    void begin_frame(uint64_t frame_index);
    void draw(std::span<RenderNode> nodes);
    // TODO: Make frame dependent:
    RenderNode load_node(RenderInstanceBlockID instance_block, MeshID mesh);
    TextureID load_texture(const CombinedImage& image, SamplerID sampler);
    SamplerID load_sampler(const CombinedSampler& sampler);
    MaterialID load_material(const CombinedMaterial& material);
    MeshID load_mesh(const CombinedMesh& mesh);
    RenderInstanceBlockID load_instances(std::span<RenderInstanceData> data,
                                         MeshID mesh);
    void update_camera(const Camera& camera);
    void update_instances(RenderInstanceBlockID block_id,
                          std::span<RenderInstanceData> data);

    void remove_texture(TextureID id);
    void remove_instance_block(RenderInstanceBlockID id);
    void remove_mesh(MeshID id);
    void remove_material(MaterialID id);
    void remove_sampler(SamplerID id);

    void regenerate_draws(std::span<RenderNode> nodes);

    void idle();

    void resize(uint32_t width, uint32_t height);

    [[nodiscard]]
    std::pair<Instance, vk::SurfaceKHR> destroy();

  private:
    class Impl;
    std::unique_ptr<Impl> impl;
};
} // namespace effect::renderer

#endif
