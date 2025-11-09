#include "effect/debug/logger.h"
#include <cstdlib>
#include <iostream>
#include <print>

using namespace effect;

void effect::log_err(std::string message, std::source_location source_info,
                     bool fatal) {
    std::println(std::clog, "[Effect Renderer ERROR] in {} on line {}: {}",
                 source_info.file_name(), source_info.line(), message);
    if (fatal) {
        std::abort();
    }
}
