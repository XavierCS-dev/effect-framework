#ifndef EFFECT_VULKAN_QUEUE_H
#define EFFECT_VULKAN_QUEUE_H

#include "effect/descriptors/renderpass_descriptors.h"
#include "effect/util/util_macros.h"
#include "effect_vulkan/image/colour_attachment.h"
#include "effect_vulkan/image/depth_attachment.h"
#include "effect_vulkan/renderpass/renderpass.h"
#include "effect_vulkan/swapchain/render_attachment.h"
#include <vector>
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
    GETTER_PRIVATE(queue)

    Queue(vk::CommandPool cmd_pool, std::vector<vk::CommandBuffer> cmd_buffers,
          std::vector<vk::CommandBuffer> staged_cmd_buffers,
          std::vector<vk::CommandBuffer> submitted_cmd_buffers,
          vk::Semaphore timeline_semaphore, uint64_t semaphore_target,
          vk::Queue queue, uint32_t queue_family, vk::Device device)
        : m_cmd_pool{cmd_pool}, m_cmd_buffers{cmd_buffers},
          m_staged_cmd_buffers{staged_cmd_buffers},
          m_submitted_cmd_buffers{submitted_cmd_buffers},
          m_timeline_semaphore{timeline_semaphore},
          m_semaphore_target{semaphore_target}, m_queue{queue},
          m_queue_family{queue_family}, m_device{device} {}

    // Will stall as this will directly copy to host visibly memory, can be
    // fixed when multithrading introduced
    void write_buffer();
    void write_texture();
    RenderPass create_renderpass(RenderPassDesc desc,
                                 ColourAttachment& colour_attachment);
    void consume_renderpass(RenderPass&& renderpass);
    void instant_submit(); // instantly submit a command buffer recording, stall
                           // until done
    void submit();
    void idle();

    void destroy();

  private:
    vk::CommandPool m_cmd_pool{};
    std::vector<vk::CommandBuffer> m_cmd_buffers{};
    std::vector<vk::CommandBuffer> m_staged_cmd_buffers{};
    std::vector<vk::CommandBuffer> m_submitted_cmd_buffers{};
    vk::Semaphore m_timeline_semaphore{};
    vk::Semaphore m_render_semaphore{nullptr};
    uint64_t m_semaphore_target{};
    vk::Queue m_queue{};
    uint32_t m_queue_family{};
    vk::Device m_device{};
};

} // namespace effect::api::vulkan

#endif
