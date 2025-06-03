#ifndef EFFECT_VULKAN_RENDERPASS_H
#define EFFECT_VULKAN_RENDERPASS_H

namespace effect::api::vulkan {
class RenderPass {
  public:
    void set_window_resolution();
    void set_render_resolution();
    void bind_descripttors();
    void bind_vertex_buffer();
    void bind_index_buffer();
    void draw_indexed();
    void push_constants();
    void bind_pipeline();
};

} // namespace effect::api::vulkan

#endif
