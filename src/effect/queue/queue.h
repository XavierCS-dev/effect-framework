#ifndef EFFECT_EFFECT_QUEUE_H
#define EFFECT_EFFECT_QUEUE_H

namespace effect {

class Queue {
  public:
    void write_buffer();
    void write_texture();
    void write_push_constants();
    void submit();

  private:
};

} // namespace effect

#endif
