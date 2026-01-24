#ifndef EFFECT_ENGINE_API_CHECK
#define EFFECT_ENGINE_API_CHECK

#include <stdint.h>
extern "C" {
void EfeCheckEngineAPI(const char* api_string, uint32_t str_length);
}

#endif
