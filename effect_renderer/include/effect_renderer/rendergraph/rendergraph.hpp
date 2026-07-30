#ifndef EFFECT_RENDERER_RENDERGRAPH_HPP
#define EFFECT_RENDERER_RENDERGRAPH_HPP

#include "effect_renderer/rendergraph/render_resource.hpp"
#include "effect_renderer/rendergraph/renderpass.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/image/image.hpp"
#include "effect_vulkan/pipeline/pipeline.hpp"
#include "vulkan/vulkan.hpp"
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <vulkan/vulkan.hpp>

namespace effect::renderer {

class RenderGraph {
  public:
    void create_image(const vulkan::ImageDesc& desc, ResourceLifetime lifetime);
    void create_buffer(const vulkan::BufferDesc& desc,
                       ResourceLifetime lifetime);
    void create_pipeline(const vulkan::PipelineDesc& desc);
    void add_pass(const GraphicsPass& pass);

    void compile(vulkan::GPUResources& gpu_resources);
    void execute();

  private:
    std::unordered_map<std::string, int> m_resources{};
    std::vector<GraphicsPass> m_graphics_passes{};
    vk::Semaphore m_timeline_sempahore{};
    uint64_t m_semaphore_counter{};
};

} // namespace effect::renderer

#endif
