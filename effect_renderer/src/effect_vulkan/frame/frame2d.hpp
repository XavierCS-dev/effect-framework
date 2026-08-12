#ifndef EFFECT_VULKAN_FRAME_2D_HPP
#define EFFECT_VULKAN_FRAME_2D_HPP

#include "effect_renderer/common.hpp"
#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/common.hpp"
#include "effect_vulkan/data/uniform_data.hpp"
#include "effect_vulkan/frame/frame.hpp"
#include "effect_vulkan/transfer/transfer_queue.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "vulkan/vulkan.hpp"
#include <cstdint>
#include <vulkan/vulkan_core.h>
namespace effect::renderer::vulkan {

class Frame2D {
  public:
    vk::CommandBuffer command_buffer() { return m_frame.command_buffer(); }
    vk::Semaphore timeline_semaphore() { return m_frame.timeline_semaphore(); }
    uint64_t semaphore_target() { return m_frame.semaphore_target(); }
    Frame& frame() { return m_frame; }
    uint64_t instance_offset() { return m_instance_offset; }
    BufferHandle uniform_buffer() { return m_uniform_buffer; }
    BufferHandle instance_buffer() { return m_instance_buffer; }

    Frame2D(Frame frame, BufferHandle instance_buffer,
            BufferHandle uniform_buffer)
        : m_frame{std::move(frame)},
          m_instance_buffer{std::move(instance_buffer)},
          m_uniform_buffer{std::move(uniform_buffer)} {}

    static Frame2D build(const Device& device, const Queue& queue,
                         GPUResources& gpu_resources);
    void wait_and_reset(const Device& device);
    void destroy(const Device& device, GPUResources& resources);

    void write_uniform(const Device& device, TransferQueue& queue,
                       GPUResources& gpu_resources, const UniformData& data);
    /// Returns instancce offset in terms of elements
    size_t write_instance_data(const Device& device, TransferQueue& queue,
                               GPUResources& gpu_resources,
                               std::span<PixelActor2D> data);

  private:
    Frame m_frame;
    BufferHandle m_instance_buffer;
    BufferHandle m_uniform_buffer;
    std::array<UniformData, 1> m_uniform_data{};
    size_t m_instance_offset{0};
};
} // namespace effect::renderer::vulkan

#endif
