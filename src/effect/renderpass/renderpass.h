#ifndef EFFECT_EFFECT_RENDERPASS_H
#define EFFECT_EFFECT_RENDERPASS_H

#include "effect/descriptors/descriptors.h"
#include "effect/pipeline/descriptor_set.h"
#include "effect/pipeline/pipeline.h"
#include "effect/pipeline/pipeline_descriptor.h"
#include <vector>

namespace effect {
class RenderPass {
  public:
    void set_pipeline(Pipeline& pipeline);
    void set_descriptors(std::vector<DescriptorSet> sets);
    void push_constants(PushConstantsDesc desc);
    void set_viewport(Extent2D extent, uint32_t x, uint32_t y);
    void set_scissor(Extent2D extent, uint32_t x, uint32_t y);
    void set_index_buffer();
    void set_vertex_buffer();
    void draw();
    void draw_indexed(uint32_t index_count, uint32_t instance_count,
                      uint32_t first_index, int32_t vertex_offset,
                      uint32_t first_instance);

  private:
};
} // namespace effect

#endif
