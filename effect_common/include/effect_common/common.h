#ifndef EFFECT_COMMON_COMMON_H
#define EFFECT_COMMON_COMMON_H

#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct EfeGenIndex {
    uint32_t index;
    uint32_t generation;
} EfeGenIndex;

typedef uint32_t EfeModelAssetID;

#ifdef __cplusplus
}
#endif

#endif
