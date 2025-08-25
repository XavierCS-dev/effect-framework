#ifndef EFFECT_EFFECT_BITFLAGS_H
#define EFFECT_EFFECT_BITFLAGS_H

#include <bitset>
#include <cstdint>
namespace effect {

#define BIT_FLAGS _effect_bitflags_enum_type

template <typename T>
concept FlagBits = requires(T a) { T::BIT_FLAGS; };

template <typename T> struct BitFlags {
    std::bitset<64> bitflags{};

    BitFlags() {}

    BitFlags(T flag)
        : bitflags{std::bitset<64>{}.set(static_cast<uint64_t>(flag))} {}

    BitFlags<T> operator|(T right) {
        bitflags.set(static_cast<uint64_t>(right));
        return *this;
    }

    BitFlags<T> operator|(BitFlags<T> right) {
        bitflags |= right.bitflags;
        return *this;
    }

    bool test(size_t position) { return bitflags.test(position); }
};

struct FlagBitsType {
    void is_effect_flag_bits();
};

// Maybe solve with concepts... if you forget, this causes ambiguity errors,
// need to restict to my own enums
template <FlagBits T> inline effect::BitFlags<T> operator|(T left, T right) {
    return std::bitset<64>{}
        .set(static_cast<uint64_t>(left))
        .set(static_cast<uint64_t>(right));
}

} // namespace effect

#endif
