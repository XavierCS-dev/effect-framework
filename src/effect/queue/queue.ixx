module;

export module EffectRenderer.effect.queue;

export namespace effect {

class Queue {
  public:
    void write_buffer();
    void write_texture();
    void submit();

  private:
};

} // namespace effect
