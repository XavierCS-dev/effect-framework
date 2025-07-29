#ifndef EFFECT_EFFECT_BITFLAGS_H
#define EFFECT_EFFECT_BITFLAGS_H

#include <bitset>
#include <cstddef>
#include <cstdint>
namespace effect {

class BitFlagsType {};

template <typename T> struct BitFlags {
    std::bitset<64> bitflags{};

    BitFlags<T> operator|(T right) {
        bitflags.set(static_cast<uint64_t>(right));
        return *this;
    }

    BitFlags<T> operator|(BitFlags<T> right) {
        bitflags |= right.bitflags;
        return *this;
    }
};

// Maybe solve with concepts... if you forget, this causes ambiguity errors,
// need to restict to my own enums
template <typename T> inline effect::BitFlags<T> operator|(T left, T right) {
    return std::bitset<64>{}
        .set(static_cast<uint64_t>(left))
        .set(static_cast<uint64_t>(right));
}

} // namespace effect

#endif
