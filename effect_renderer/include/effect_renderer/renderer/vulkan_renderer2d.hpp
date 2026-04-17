#ifndef EFFECT_RENDERER_VULKAN_RENDERER_2D_HPP
#define EFFECT_RENDERER_VULKAN_RENDERER_2D_HPP

#include "effect_renderer/common.hpp"
#include "effect_renderer/renderer/instance.hpp"
#include "effect_vulkan/descriptors/descriptor_pool.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/frame/frame.hpp"
#include "effect_vulkan/image/depth_image.hpp"
#include "effect_vulkan/image/draw_image.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include "effect_vulkan/swapchain/swapchain.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "vulkan/vulkan.hpp"
#include <algorithm>
#include <cstdint>
#include <effect_vulkan/queue/queue.hpp>
#include <filesystem>
#include <string_view>

namespace effect::renderer::vulkan {

struct FrameIndices {
    uint64_t frame_number;
    uint64_t frame_in_flight;
};

struct Renderer2DDesc {
    const char* app_name;
    bool debug;
    uint32_t window_width;
    uint32_t window_height;
    vk::SurfaceKHR surface;
    PresentMode present_mode;
    Instance instance;
};

class Renderer2D {
  public:
    Renderer2D(Instance instance, Device device, Queue queue,
               Swapchain swapchain, std::vector<Frame> frames,
               vk::Extent2D window_size, Pipeline pipeline,
               DrawImage draw_image, DepthImage depth_image)
        : m_instance(std::move(instance)), m_device{std::move(device)},
          m_queue{std::move(queue)}, m_swapchain{std::move(swapchain)},
          m_frames{std::move(frames)}, m_window_size{window_size},
          m_pipeline{std::move(pipeline)}, m_draw_image{std::move(draw_image)},
          m_depth_image{std::move(depth_image)} {}

    static Renderer2D build(Renderer2DDesc desc);

    SpriteID load_sprite(std::filesystem::path image, std::string_view name);
    // Left-most atlas column has index 0, top-most atlas row has index 0.
    SpriteID load_sprite_from_atlas(std::filesystem::path image,
                                    SpriteAtlasInfo atlas_info,
                                    SpriteAtlasIndex atlas_index,
                                    std::string_view name);

    void begin_frame(uint64_t frame_number);
    void draw_sprite(glm::mat4 position, SpriteID sprite);
    void draw_sprite_batch(std::span<glm::mat4> positions, SpriteID sprite);
    void end_frame();

    Renderer2D& operator=(const Renderer2D) = delete;
    Renderer2D(const Renderer2D&) = delete;
    Renderer2D& operator=(Renderer2D&&) = delete;
    Renderer2D(Renderer2D&&) = delete;
    ;
    ~Renderer2D() = default;

  private:
    Instance m_instance;
    Device m_device;
    Queue m_queue;
    Swapchain m_swapchain;
    std::vector<Frame> m_frames;
    FrameIndices m_frame_indices{};
    vk::Extent2D m_window_size;
    Pipeline m_pipeline;
    DrawImage m_draw_image;
    DepthImage m_depth_image;
    DescriptorPool m_decriptor_pool;
    DescriptorSet m_sprite_set;
};
} // namespace effect::renderer::vulkan

#endif
