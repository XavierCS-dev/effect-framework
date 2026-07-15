#ifndef EFFECT_RENDERER_RENDERGRAPH_HPP
#define EFFECT_RENDERER_RENDERGRAPH_HPP

#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/data/render_data.hpp"
#include "effect_vulkan/image/image.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include "vulkan/vulkan.hpp"
#include <functional>
#include <string>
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

enum class RenderResourceAccess {
    eRead,
    eWrite,
    eReadWrite,
};

enum class RenderResourceBinding {
    eVertexBuffer,
    eIndexBuffer,
    eStorageBuffer,
    eColourAttachment,
    eDepthImage,
    eSampledImage,
    eSampler,
};

// TODO: Consider the fact that handles may go stale..eg reallocation!
// also don't store barriers in handles, store elsewhere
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
        RenderResourceBinding resource_binding{};
        RenderResourceAccess usage;
    };

    struct RenderPassOutput {
        std::string_view name{};
        RenderResourceBinding resource_binding{};
    };

    struct RenderPass {
        std::string_view name{};
        std::string_view pipeline{};
        std::vector<RenderPassInput> inputs{};
        std::vector<RenderPassOutput> outputs{};
        std::function<void(RenderGraph::Context&)> func{};
    };

    struct Node {
        std::string_view name{};
        std::unordered_set<std::string_view> dependencies{};
    };

    void add_resource(std::string_view resource);
    void add_pass(const RenderPass& pass);

    void compile(vulkan::RenderData& render_data);
    void execute();

  private:
    struct Job {
        Context context;
        std::function<void(RenderGraph::Context&)> func{};
    };

    std::unordered_set<std::string> m_resources{};
    std::unordered_map<std::string, RenderPass> m_passes{};
    std::unordered_map<std::string, std::string> m_resource_producers{};
    std::vector<Job> m_jobs{};
    vk::Semaphore m_timeline_sempahore{};
    uint64_t m_semaphore_counter{};
};

} // namespace effect::renderer

#endif
