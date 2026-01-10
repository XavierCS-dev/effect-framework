#include "effect_vulkan/pipeline/pipeline.h"

using namespace effect::api::vulkan;

void Pipeline::destroy(const Device& device) {
    device.device().destroyPipelineLayout(m_layout);
    device.device().destroyPipeline(m_pipeline);
}
