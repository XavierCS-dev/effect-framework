#ifndef EFFECT_EFFECT_QUEUE_H
#define EFFECT_EFFECT_QUEUE_H

#include "effect/buffer/buffer.h"
#include "effect/buffer/buffer_descriptor.h"
#include "effect/image/image.h"
#include "effect/image/image_descriptor.h"
#include "effect/renderpass/renderpass.h"
#include "effect/renderpass/renderpass_descriptor.h"
namespace effect {

class Queue {
  public:
    void write_buffer(Buffer& buffer, BufferWriteDesc desc);
    void write_image(Image& image, ImageWriteDesc desc);
    void write_push_constants();
    RenderPass create_renderpass(RenderPassDesc desc);
    void consume_renderpass(RenderPass&& render_pass);
    void submit();

  private:
};

} // namespace effect

#endif
