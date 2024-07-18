#include "engine_builder.h"
#include <print>

int main(void) {
    auto engine = effect::Engine2DBuilder{}
                      .set_validation_layers(true)
                      .build();

    engine.run();
}
