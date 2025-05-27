#ifndef EFFECT_EFFECT_QUEUE_CONCEPT_H
#define EFFECT_EFFECT_QUEUE_CONCEPT_H

namespace effect {

template <typename T>
concept QueueType = requires(T a) {
    a.write_buffer();
    a.write_texture();
    a.write_renderpass();
    a.submit();
};

} // namespace effect

#endif
