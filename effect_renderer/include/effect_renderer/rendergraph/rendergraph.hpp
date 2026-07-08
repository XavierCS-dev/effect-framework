#ifndef EFFECT_RENDERER_RENDERGRAPH_HPP
#define EFFECT_RENDERER_RENDERGRAPH_HPP

#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/image/image.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include "vulkan/vulkan.hpp"
#include <functional>
#include <unordered_map>
#include <vector>
#include <vulkan/vulkan.hpp>

namespace effect::renderer {

// These resources don't necessarily correspond to a real buffer or image that
// exist, but rather they correspond to a particular resourced in a particular
// state, for example, a real buffer, eg entities may be transformed into
// "visible_entities" via gpu culling then a pass may rely on visible_entities,
// which is the same underlying buffer as entities, just in a particular state

// User responsible for putting in the push constants
struct BufferResource {
    std::string_view name;
};

// Shader stage should be handled by descriptors if necessary
/// Distinct from textures, this includes draw or swapchain image, swapchain
/// image has a built in ID.
struct ImageResource {
    std::string_view name;
    vk::ImageLayout desired_layout;
};

struct PipelineResource {
    std::string_view name{};
};

struct RenderImageHandle {
    vulkan::Image& image;
    vk::DependencyInfo barrier;
};

struct RenderBufferHandle {
    vk::DeviceAddress buffer_address;
};

struct RenderIndexBufferHandle {
    vulkan::UnmanagedBuffer<uint32_t>& buffer;
};

struct RenderPipelineHandle {
    vulkan::Pipeline& pipeline;
};

class RenderGraph {
  public:
    struct Context {
        vk::CommandBuffer cmd{};
        std::unordered_map<std::string_view, RenderImageHandle> images{};
        std::unordered_map<std::string_view, RenderBufferHandle> buffers{};
        std::unordered_map<std::string_view, RenderIndexBufferHandle>
            index_buffers{};
        RenderPipelineHandle pipeline;
    };

    struct RenderPass {
        std::string name{};
        std::vector<std::string_view> inputs{};
        std::vector<std::string_view> outputs{};
        std::function<void(RenderGraph::Context&)> func{};
    };

    void add_image(const ImageResource& image);
    void add_buffer(const BufferResource& buffer);
    void add_pipeline(const PipelineResource& pipeline);
    void add_pass(const RenderPass& pass);

    void compile();
    void execute();

  private:
    struct Job {
        Context context;
        std::function<void(RenderGraph::Context&)> func{};
    };

    std::unordered_map<std::string_view, BufferResource> buffer_resources{};
    std::unordered_map<std::string_view, ImageResource> image_resources{};
    std::unordered_map<std::string_view, PipelineResource> pipeline_resources{};
    std::vector<RenderPass> passes{};
    std::vector<Job> jobs{};
    vk::Semaphore timeline_sempahore{};
    uint64_t semaphore_counter{};
};

} // namespace effect::renderer

#endif
