#include "engine_builder.h"
#include <print>
#include <vulkan/vulkan_enums.hpp>

int main(void) {
    auto engine = effect::Engine2DBuilder{}
                      .set_validation_layers(true)
                      .set_present_mode(vk::PresentModeKHR::eMailbox)
                      .set_window_dimensions({1280, 720})
                      .set_render_dimensions({3840, 2160})
                      .build();

    engine.run();
}
