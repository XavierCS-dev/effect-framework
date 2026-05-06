#ifndef EFFECT_VULKAN_FRAME_2D_HPP
#define EFFECT_VULKAN_FRAME_2D_HPP

#include "effect_renderer/primitives/uniform_data.hpp"
#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/data/sprite_instance.hpp"
#include "effect_vulkan/frame/frame.hpp"
#include "effect_vulkan/transfer/transfer_queue.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "vulkan/vulkan.hpp"
#include <algorithm>
#include <cstdint>
#include <vulkan/vulkan_core.h>
namespace effect::renderer::vulkan {

struct Frame2DDesc {
    const Device& device;
    const Queue& queue;
};

class Frame2D {
  public:
    vk::CommandBuffer command_buffer() { return m_frame.command_buffer(); }
    vk::Semaphore timeline_semaphore() { return m_frame.timeline_semaphore(); }
    uint64_t semaphore_target() { return m_frame.semaphore_target(); }
    Frame& frame() { return m_frame; }
    uint64_t instance_offset() { return m_instance_offset; }
    UnmanagedBuffer<SpriteUniformData>& uniform_buffer() {
        return m_uniform_buffer;
    }
    UnmanagedBuffer<glm::mat4>& instance_buffer() { return m_instance_buffer; }

    Frame2D(Frame frame, UnmanagedBuffer<glm::mat4> instance_buffer,
            UnmanagedBuffer<SpriteUniformData> uniform_buffer)
        : m_frame{std::move(frame)},
          m_instance_buffer{std::move(instance_buffer)},
          m_uniform_buffer{std::move(uniform_buffer)} {}

    static Frame2D build(const Frame2DDesc& desc);
    void wait_and_reset(const Device& device);
    void destroy(const Device& device);

    void write_uniform(const Device& device, TransferQueue& queue,
                       const SpriteUniformData& data);
    /// Returns instancce offset in terms of elements
    size_t write_instance_data(const Device& device, TransferQueue& queue,
                               std::span<glm::mat4> data);

  private:
    Frame m_frame;
    UnmanagedBuffer<glm::mat4> m_instance_buffer;
    UnmanagedBuffer<SpriteUniformData> m_uniform_buffer;
    std::array<SpriteUniformData, 1> m_uniform_data{};
    size_t m_instance_offset{0};
};
} // namespace effect::renderer::vulkan

#endif
