#ifndef EFFECT_VULKAN_QUEUE_H
#define EFFECT_VULKAN_QUEUE_H

#include "effect_vulkan/queue/queue_descriptors.h"
#include "effect_vulkan/renderpass/renderpass.h"
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::api::vulkan {

// threadpools for rebar host visible copies etc can come later
/*
Have a one time submit function for new data such as vertices or image
Per frame data submitted together with everything else just before draw actions
occur


2. write instance, image, vertex data with write buffer / write texture
3. Create a render pass with own command buffer.
4. Render pass push constants such as vertex buffer address.
5. Render pass binds pipelines, descriptors, index buffer etc.
6. Render pass issues draw calls.
7. Queue consumes render pass.
8. Queue.submit is called
9. Submit all instance data + changeed texture data with signal semaphore.
10. Submit render pass command buffer but it waits on previous semaphore value,
ie for data to be submitted. WARNING: Rebar transfers will need to be waited
on separetely when multithreading!!!!
10.1 IMPORTANT: Use semaphore provided by swapchain via render attachment as
signal semaphore.
Do not forget to NOT use more than 1 frame in flight as it will increase input
lag

*/
class Queue {
  public:
    void write_buffer();
    void write_texture();
    RenderPass create_renderpass();
    void consume_renderpass();
    void submit();

  private:
    vk::CommandPool m_cmd_pool{};
    std::vector<vk::CommandBuffer> m_cmd_buffers{};
    std::vector<vk::CommandBuffer> m_staged_cmd_buffers{};
    std::vector<vk::CommandBuffer> m_submitted_cmd_buffers{};
    vk::Semaphore m_timeline_semaphore{};
};

} // namespace effect::api::vulkan

#endif
