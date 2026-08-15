#ifndef EFFECT_RENDERER_VULKAN_RENDERER_2D_HPP
#define EFFECT_RENDERER_VULKAN_RENDERER_2D_HPP

#include "effect_common/debug/error.hpp"
#include "effect_common/gen_vec/gen_vec.hpp"
#include "effect_graphics/camera/camera.hpp"
#include "effect_renderer/common.hpp"
#include "effect_renderer/renderer/instance.hpp"
#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/common.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/descriptors/descriptor_pool.hpp"
#include "effect_vulkan/descriptors/descriptor_set.hpp"
#include "effect_vulkan/device/device.hpp"
#include "effect_vulkan/frame/frame.hpp"
#include "effect_vulkan/frame/frame2d.hpp"
#include "effect_vulkan/image/image.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include "effect_vulkan/swapchain/swapchain.hpp"
#include "effect_vulkan/texture/sprite_registry.hpp"
#include "effect_vulkan/transfer/transfer_queue.hpp"
#include "vulkan/vulkan.hpp"
#include <cstdint>
#include <effect_vulkan/queue/queue.hpp>
#include <expected>
#include <filesystem>
#include <memory>
#include <string_view>
#include <vulkan/vulkan_core.h>

namespace effect::renderer::vulkan {

struct FrameIndices {
    uint64_t frame_number;
    uint64_t frame_in_flight;
};

struct PixelRenderingDesc {
    /// Base resolution to simulate
    uint32_t base_width{1};
    uint32_t base_height{1};
    /// Scales sprites relative to base resolution.
    /// Integer scale factors are recommended
    float scale_factor{1};
};

struct Renderer2DDesc {
    const char* app_name;
    bool debug;
    uint32_t window_width;
    uint32_t window_height;
    vk::SurfaceKHR surface;
    PresentMode present_mode;
    Instance instance;
    PixelRenderingDesc pixel_rendering;
};

// TODO Temporary while not using rendergraph
struct ResourceIDs {
    PipelineHandle draw_pipeline{};
    PipelineHandle post_process_pipeline{};
    ImageHandle draw_image{};
    ImageHandle depth_image{};
    BufferHandle index_buffer{};
    DescriptorSetHandle post_process_set{};
    SamplerHandle draw_image_sampler{};
    SamplerHandle depth_image_sampler{};
};

class Renderer2D {
  public:
    Renderer2D(Instance instance, std::unique_ptr<Device> device, Queue queue,
               Swapchain swapchain, std::vector<Frame2D> frames,
               vk::Extent2D window_size, DescriptorPool descriptor_pool,
               SpriteRegistry sprite_registry, GPUResources gpu_resources,
               std::unique_ptr<TransferQueue> transfer_queue, Camera2D camera,
               PixelScaling pixel_scaling, float aspect_ratio,
               ResourceIDs resource_ids, ImageDesc draw_image_desc,
               ImageDesc depth_image_desc)
        : m_instance(std::move(instance)), m_device{std::move(device)},
          m_queue{std::move(queue)}, m_swapchain{std::move(swapchain)},
          m_frames{std::move(frames)}, m_window_size{window_size},
          m_descriptor_pool{std::move(descriptor_pool)},
          m_sprite_registry{std::move(sprite_registry)},
          m_gpu_resources{std::move(gpu_resources)},
          m_transfer_queue{std::move(transfer_queue)},
          m_camera{std::move(camera)}, m_pixel_scaling(pixel_scaling),
          m_aspect_ratio{aspect_ratio}, m_resource_ids{std::move(resource_ids)},
          m_draw_image_desc{draw_image_desc},
          m_depth_image_desc{depth_image_desc} {}

    static std::unique_ptr<Renderer2D> build(Renderer2DDesc desc);

    Instance& instance() { return m_instance; };
    vk::SurfaceKHR surface() { return m_swapchain.surface(); };
    void idle();
    void resize(uint32_t width, uint32_t height);
    float aspect_ratio() { return m_aspect_ratio; }

    std::expected<SpriteID, common::SpriteError>
    load_sprite(std::filesystem::path image, std::string_view name);

    // Left-most atlas column has index 0, top-most atlas row has index 0.
    SpriteID load_sprite_from_atlas(std::filesystem::path image,
                                    SpriteAtlasInfo atlas_info,
                                    SpriteAtlasIndex atlas_index,
                                    std::string_view name);

    Dimensions2D sprite_size_pixels(SpriteID id);
    Size2D sprite_size(SpriteID id);

    void begin_frame();
    void draw_sprite(PixelActor2D transform, SpriteID sprite);
    void draw_sprite_batch(std::span<PixelActor2D> transforms, SpriteID sprite);
    void end_frame();

    Renderer2D& operator=(const Renderer2D) = delete;
    Renderer2D(const Renderer2D&) = delete;
    Renderer2D& operator=(Renderer2D&&) = delete;
    Renderer2D(Renderer2D&& other) = delete;
    ~Renderer2D();

  private:
    void m_resize();
    Instance m_instance;
    std::unique_ptr<Device> m_device;
    Queue m_queue;
    Swapchain m_swapchain;
    std::vector<Frame2D> m_frames;
    FrameIndices m_frame_indices{0, 0};
    vk::Extent2D m_window_size;
    DescriptorPool m_descriptor_pool;
    SpriteRegistry m_sprite_registry;
    GPUResources m_gpu_resources;
    std::unique_ptr<TransferQueue> m_transfer_queue;
    bool m_resize_needed{false};
    vk::Extent2D m_new_size{};
    renderer::Camera2D m_camera{};
    PixelScaling m_pixel_scaling{};
    float m_aspect_ratio{};
    ResourceIDs m_resource_ids{};
    ImageDesc m_draw_image_desc{};
    ImageDesc m_depth_image_desc{};
};
} // namespace effect::renderer::vulkan

#endif
