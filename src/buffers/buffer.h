#ifndef EFFECT_BUFFER_H
#define EFFECT_BUFFER_H

#include "vk_mem_alloc.h"

namespace effect {

class Buffer {};

class BufferBuilder {
  public:
    Buffer build();

    BufferBuilder& set_next(void* next);

  private:
};

} // namespace effect
#endif
