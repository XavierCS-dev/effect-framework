#ifndef EFFECT_EFFECT_QUEUE_CONCEPT_H
#define EFFECT_EFFECT_QUEUE_CONCEPT_H

#include "effect/renderpass/renderpass.h"
#include "effect/renderpass/renderpass_concept.h"
#include <concepts>
namespace effect {

template <typename T>
concept QueueType = requires(T a) {
    a.write_buffer();
    a.write_texture();
    { a.create_renderpass() } -> RenderPassType;
    a.consume_renderpass();
    a.submit();
    a.instant_submit();
    a.destroy();
};

} // namespace effect

#endif
