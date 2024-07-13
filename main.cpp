#include "engine_builder.h"
#include <print>

int main(void) {
    auto engine = effect::Engine2DBuilder{}
                      .set_app_name("Memes")
                      .set_present_mode(vk::PresentModeKHR::eMailbox)
                      .set_validation_layers(true)
                      .set_window_dimensions({.width = 1280, .height = 720})
                      .build();
    std::println("Hello, World!");

    engine.run();
}
