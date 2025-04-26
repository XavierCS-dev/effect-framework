module;

export module EffectRenderer.effect.device;

export namespace effect {

class Device {
  public:
    void create_pipeline();
    void create_swapchain();
    void create_texture();
    void create_pipeline_layout();
    void create_buffer();

  private:
};

} // namespace effect
