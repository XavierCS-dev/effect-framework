#include "renderer_builder.h"

using namespace effect;

Renderer RendererBuilder::build() {
    init_instance();
    init_handles();
    init_command_pool();
    init_allocator();
    init_draw_image();
    return Renderer{this->m_handles, this->m_command_pool, this->m_swapchain,
                    this->m_allocator, this->m_draw_image};
}
