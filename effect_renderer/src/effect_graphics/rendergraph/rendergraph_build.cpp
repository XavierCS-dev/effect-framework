#include "effect_renderer/rendergraph/rendergraph.hpp"
#include "effect_vulkan/data/gpu_resources.hpp"
#include "effect_vulkan/device/device.hpp"
#include <memory>

using namespace effect::renderer;

std::unique_ptr<RenderGraph>
RenderGraph::build(const vulkan::Device& device,
                   vulkan::GPUResources& gpu_resources) {
    return std::make_unique<RenderGraph>(device, gpu_resources);
}
