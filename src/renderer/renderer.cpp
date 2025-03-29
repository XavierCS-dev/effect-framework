#include "renderer.h"
#include "effect_debug.h"

using namespace effect;

EffectError Renderer::draw() {
    auto next_img = this->m_swapchain.next_image(
        this->m_handles, this->m_command_pool, this->m_frame);
    this->m_command_pool.submit(this->m_handles);
    std::array<vk::Semaphore, 1> semaphore = {this->m_command_pool.semaphore()};
    this->m_swapchain.present(this->m_handles, semaphore, next_img);
    this->m_command_pool.reset_buffers(this->m_handles);
    ++this->m_frame;

    return EffectError::Success;
}

void Renderer::destroy() {
    this->m_draw_image.destroy(this->m_handles, this->m_allocator);
    this->m_command_pool.reset_buffers(
        this->m_handles); // Ensure semaphores etc aren't in use
    this->m_command_pool.destroy(this->m_handles);
    this->m_swapchain.destroy(this->m_handles);
    this->m_handles.destroy();
}
