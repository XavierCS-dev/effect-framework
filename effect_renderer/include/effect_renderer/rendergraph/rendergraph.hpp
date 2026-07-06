#ifndef EFFECT_RENDERER_RENDERGRAPH_HPP
#define EFFECT_RENDERER_RENDERGRAPH_HPP

/*
There are several things that need to be addressed here.
Scope:
- Coordinates use of buffers and orders draw / post pocessing / compute passes
that happen in a strict order for now
- Stores only references to buffers, the actual buffers are stored elsewhere.
- Contains a command buffer and provides access for a submit.
- Issues draw calls
- Performs operations in a serial manner if there are chains of dependencies.
- Render graph is resolved once, all passes provided at the start of a scene
Questions:
 - What options can a user supply to a render pass?
 - How does a user specify to use a specific buffer?
 - How will read / write dependencies be defined?
 - How are images specified?
 - How are pipelines / shaders specified?
 - Are viewports and scissors specified?
 - are push constants specified? How would that would?
 - How does the render graph interact with frames in flight?
 - How are memory barries managed?
 - Will useless passes be culled?
 - How do passes select things like the array of texture descriptors?
*/

#include "effect_renderer/common.hpp"
#include <vector>
namespace effect::renderer {

enum class RenderPassType {
    eGraphics,
    eCompute,
};

enum class RenderPassUsage { eRead, eWrite, eReadWrite };

struct BufferUsageDesc {
    BufferID buffer{};
    RenderPassUsage usage{};
};

struct InputImageAttachmentDesc {
    ImageID image{};
    RenderPassUsage usage{};
};

struct OutputImageAttachmentDesc {
    ImageID image{};
};

struct RenderPass {
    RenderPassType pass_type{};
    std::vector<BufferUsageDesc> buffer_usgae{};
    // Used for local read, eg post processing
    std::vector<InputImageAttachmentDesc> input_image_desc{};
    std::vector<OutputImageAttachmentDesc> output_image_desc{};
    PipelineID pipeline{};
    Viewport viewport{};
    Rect2D scissor{};
};

class RenderGraph {
  public:
    void add_pass(const RenderPass& pass);

    void reset_graph();
    void resolve_graph();

  private:
};

} // namespace effect::renderer

#endif
