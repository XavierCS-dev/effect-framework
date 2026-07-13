#ifndef EFFECT_RENDERER_RENDERGRAPH_HPP
#define EFFECT_RENDERER_RENDERGRAPH_HPP

#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/data/render_data.hpp"
#include "effect_vulkan/image/image.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include "vulkan/vulkan.hpp"
#include <functional>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <vulkan/vulkan.hpp>

namespace effect::renderer {

// These resources don't necessarily correspond to a real buffer or image that
// exist, but rather they correspond to a particular resourced in a particular
// state, for example, a real buffer, eg entities may be transformed into
// "visible_entities" via gpu culling then a pass may rely on visible_entities,
// which is the same underlying buffer as entities, just in a particular state

enum class RenderResourceUsage {
    eReadOnly,
    eReadAndWrite,
};

enum class RenderResourceType { eBuffer, eImage, eSampler, ePipeline };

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

struct SamplerResource {
    std::string_view name{};
};

struct RenderImageHandle {
    vulkan::Image& image;
    vk::DependencyInfo barrier;
};

struct RenderBufferHandle {
    vulkan::UnmanagedBuffer& buffer;
};

struct RenderPipelineHandle {
    vulkan::Pipeline& pipeline;
};

class RenderGraph {
  public:
    struct Context {
        vk::CommandBuffer cmd{};
        std::vector<RenderImageHandle> images{};
        std::vector<RenderBufferHandle> buffers{};
        RenderPipelineHandle pipeline;
    };

    struct RenderPassInput {
        std::string_view name{};
        RenderResourceType resource_type{};
        RenderResourceUsage usage;
    };

    struct RenderPassOutput {
        std::string_view name{};
        RenderResourceType resource_type{};
    };

    struct RenderPass {
        std::string_view name{};
        std::vector<RenderPassInput> inputs{};
        std::vector<RenderPassOutput> outputs{};
        std::function<void(RenderGraph::Context&)> func{};
    };

    struct Node {
        std::unordered_set<std::string_view> inputs{};
        std::unordered_set<std::string_view> outputs{};
        std::unordered_set<std::string_view> dependencies{};
    };

    void add_image(const ImageResource& image);
    void add_buffer(const BufferResource& buffer);
    void add_pipeline(const PipelineResource& pipeline);
    void add_sampler(const SamplerResource& sampler);
    void add_pass(const RenderPass& pass);

    void compile(vulkan::RenderData& render_data);
    void execute();

  private:
    struct Job {
        Context context;
        std::function<void(RenderGraph::Context&)> func{};
    };

    std::unordered_map<std::string, BufferResource> m_buffer_resources{};
    std::unordered_map<std::string, ImageResource> m_image_resources{};
    std::unordered_map<std::string, PipelineResource> m_pipeline_resources{};
    std::unordered_map<std::string, SamplerResource> m_sampler_resources{};
    std::vector<RenderPass> m_passes{};
    std::vector<Job> m_jobs{};
    vk::Semaphore m_timeline_sempahore{};
    uint64_t m_semaphore_counter{};
};

} // namespace effect::renderer

#endif
