#ifndef EFFECT_VULKAN_FRAME_H
#define EFFECT_VULKAN_FRAME_H

#include "effect_renderer/primitives/render_instance_data.hpp"
#include "effect_renderer/primitives/uniform_data.hpp"
#include "effect_vulkan/buffers/buffer.h"
#include "effect_vulkan/descriptors/descriptor_pool.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/rendering/render_instance.h"
#include "effect_vulkan/transfer/transfer_queue.h"
#include <array>
#include <cstdint>
#include <effect_common/util/util_macros.hpp>
#include <utility>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_handles.hpp>

namespace effect::api::vulkan {

class Queue;
class DataWriter;

struct FrameDesc {
    const Device& device;
    const Queue& queue;
};

class Frame {
  public:
    GETTER(command_buffer)
    GETTER(timeline_semaphore)
    GETTER(semaphore_target)
    GETTER_REF(uniform_buffer)
    GETTER_REF(instance_buffer)
    GETTER_REF(render_instance_blocks)

    Frame(vk::CommandPool pool, vk::CommandBuffer buffer,
          vk::Semaphore timeline_semaphore,
          UnmanagedBuffer<renderer::RenderInstanceData> instance_buffer,
          UnmanagedBuffer<renderer::UniformData> uniform_buffer)
        : m_pool{pool}, m_command_buffer{buffer},
          m_timeline_semaphore{timeline_semaphore},
          m_instance_buffer{std::move(instance_buffer)},
          m_uniform_buffer{std::move(uniform_buffer)} {}

    static Frame build(const FrameDesc& desc);

    Frame(const Frame&) = delete;
    Frame& operator=(const Frame&) = delete;
    Frame(Frame&& other) noexcept
        : acquire_semaphore{std::exchange(other.acquire_semaphore, nullptr)},
          render_semaphore{std::exchange(other.render_semaphore, nullptr)},
          swapchain_image_view{
              std::exchange(other.swapchain_image_view, nullptr)},
          swapchain_image{std::exchange(other.swapchain_image, nullptr)},
          m_pool{std::exchange(other.m_pool, nullptr)},
          m_command_buffer{std::exchange(other.m_command_buffer, nullptr)},
          m_timeline_semaphore{
              std::exchange(other.m_timeline_semaphore, nullptr)},
          m_instance_buffer{std::move(other.m_instance_buffer)},
          m_uniform_buffer{std::move(other.m_uniform_buffer)},
          m_uniform_data{std::move(other.m_uniform_data)},
          m_instance_buffer_offset{std::move(other.m_instance_buffer_offset)},
          m_semaphore_target{other.m_semaphore_target} {}
    Frame& operator=(Frame&&) = delete;
    ~Frame() = default;

    // wait on timeline semaphore then reset command pool
    void wait_and_reset(const Device& device);
    uint64_t increment_semaphore();

    void write_uniform_data(const Device& device, TransferQueue& queue,
                            const renderer::UniformData& uniform_data);
    void write_instance_data(
        const Device& device, TransferQueue& queue,
        std::span<renderer::RenderInstanceData> render_instance_data,
        std::span<RenderInstanceBlock> blocks);

    void destroy(const Device& device);

    vk::Semaphore acquire_semaphore{};
    vk::Semaphore render_semaphore{};
    vk::ImageView swapchain_image_view{};
    vk::Image swapchain_image{};

  private:
    vk::CommandPool m_pool{};
    vk::CommandBuffer m_command_buffer{};
    vk::Semaphore m_timeline_semaphore{};
    UnmanagedBuffer<renderer::RenderInstanceData> m_instance_buffer;
    UnmanagedBuffer<renderer::UniformData> m_uniform_buffer;
    std::array<renderer::UniformData, 1> m_uniform_data{};
    std::vector<RenderInstanceBlock> m_render_instance_blocks{};
    uint64_t m_instance_buffer_offset{0};
    uint64_t m_semaphore_target{0};
};

} // namespace effect::api::vulkan

#endif
