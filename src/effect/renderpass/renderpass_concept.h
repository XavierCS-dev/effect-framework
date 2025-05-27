#ifndef EFFECT_EFFECT_RENDERPASS_CONCEPT_H
#define EFFECT_EFFECT_RENDERPASS_CONCEPT_H

template <typename T>
concept RenderPassType = requires(T a) {
    a.set_window_resolution();
    a.set_render_resolution();
    a.bind_descripttors();
    a.bind_vertex_buffer();
    a.bind_index_buffer();
    a.draw_indexed();
    a.push_constants();
    a.bind_pipeline();
};

#endif
