#ifndef EFFECT_RENDERER_LOGGER_HPP
#define EFFECT_RENDERER_LOGGER_HPP

#include <iostream>
#include <print>
#include <source_location>
#include <string>
namespace effect {

void log_err(std::string message, std::source_location source_info, bool fatal);

inline void log_err(std::string message, std::source_location source_info,
                    bool fatal) {
    std::println(std::clog, "[Effect Renderer {}] in {} on line {}: {}",
                 fatal ? "ERROR" : "WARNING", source_info.file_name(),
                 source_info.line(), message);
    if (fatal) {
        std::abort();
    }
}

} // namespace effect

#endif
