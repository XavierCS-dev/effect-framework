#include "engine_builder.h"
#include <print>
#include <vulkan/vulkan_enums.hpp>

int main(void) {
    auto engine = effect::Engine2DBuilder{}
                      .set_validation_layers(true)
                      .set_present_mode(vk::PresentModeKHR::eMailbox)
                      .build();

    engine.run();
}
