#include "effect_vulkan/pipeline/pipeline.hpp"

using namespace effect::renderer::vulkan;

void Pipeline::destroy(const Device& device) {
    device.device().destroyPipelineLayout(m_layout);
    device.device().destroyPipeline(m_pipeline);
}
