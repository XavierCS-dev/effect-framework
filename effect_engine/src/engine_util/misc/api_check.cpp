#include "effect_common/debug/debug.hpp"
#include "effect_engine/misc/api_check.h"
#include <format>

const std::string ENGINE_API_VERSION = "0.0.1";

extern "C" {

void EfeCheckEngineAPI(const char* api_string, uint32_t str_length) {
    effect::verify(api_string, std::source_location::current(),
                   "Received nullptr API string");
    effect::verify(str_length > 0, std::source_location::current(),
                   "Received empty API string!");
    std::string user_api_string = std::string(api_string, str_length);
    effect::verify(
        ENGINE_API_VERSION == api_string, std::source_location::current(),
        std::format("Mimatched engine API version! Game: {}, Engine: {}",
                    api_string, ENGINE_API_VERSION));
}
}
