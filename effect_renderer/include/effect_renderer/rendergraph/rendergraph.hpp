#ifndef EFFECT_RENDERER_RENDERGRAPH_HPP
#define EFFECT_RENDERER_RENDERGRAPH_HPP

#include "effect_common/gen_vec/gen_vec.hpp"
#include "effect_renderer/common.hpp"
#include "effect_renderer/rendergraph/render_resource.hpp"
#include "effect_renderer/rendergraph/renderpass.hpp"
#include "effect_vulkan/buffers/buffer.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/device/device.hpp"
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
    explicit RenderGraph(const vulkan::Device& device) : m_device{device} {}

    void add_pass(const GraphicsPass& pass);

    void execute();

  private:
    void compile(vulkan::GPUResources& gpu_resources);

    const vulkan::Device& m_device;
    std::vector<GraphicsPass> m_graphics_passes{};
    vk::Semaphore m_timeline_sempahore{};
    uint64_t m_semaphore_counter{};
};

} // namespace effect::renderer

#endif
