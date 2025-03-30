#include "pipeline.h"
#include "vulkan_handles.h"

using namespace effect;

void Pipeline::destroy(VulkanHandles& handles) {
    handles.device.destroyPipelineLayout(this->m_layout);
    handles.device.destroyPipeline(this->m_pipeline);
}
