#include "effect_vulkan/pipeline/pipeline.h"

using namespace effect::api::vulkan;

void Pipeline::destroy() {
    m_device.destroyPipeline(m_pipeline);
    m_device.destroyPipelineLayout(m_layout);
}
