#ifndef EFFECT_CORE_EFFECT_ERROR_H
#define EFFECT_CORE_EFFECT_ERROR_H

namespace effect {
enum EffectError {
    Success, // save verbosity for when there is no error
    FileNotFound,
    OutOfMemory,
};

}

#endif
