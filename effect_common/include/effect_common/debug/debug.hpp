#ifndef EFFECT_COMMON_DEBUG_HPP
#define EFFECT_COMMON_DEBUG_HPP

#include "effect_common/debug/logger.hpp"
#include <source_location>
#include <string_view>
namespace effect {
enum EffectError {
    Success, // save verbosity for when there is no error
    FileNotFound,
    OutOfMemory,
};

inline void verify(bool condition, std::source_location location,
                   std::string_view message) {
    if (!condition) {
        effect::log_err(message, location, true);
    }
}

} // namespace effect

#endif
