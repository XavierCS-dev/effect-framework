#ifndef EFFECT_UTIL_MACROS_H
#define EFFECT_UTIL_MACROS_H

#define COMMA ,

#define SETTER(type, long_name, short_name)                                    \
    template <typename Self>                                                   \
    Self&& set_##long_name(this Self&& self, type short_name) {                \
        self.long_name = short_name;                                           \
        return self;                                                           \
    }

#define SETTER_PRIVATE(type, long_name, short_name)                            \
    template <typename Self>                                                   \
    Self&& set_##long_name(this Self&& self, type short_name) {                \
        self.m_##long_name = short_name;                                       \
        return self;                                                           \
    }

#define SETTER_EMPLACE(type, long_name, short_name)                            \
    auto& add_##short_name(type short_name) {                                  \
        this->long_name.emplace_back(short_name);                              \
        return *this;                                                          \
    }

#define GETTER(member)                                                         \
    auto member() { return this->m_##member; }

#define GETTER_REF(member)                                                     \
    auto& member() { return this->m_##member; }

#define SETTER_PTR(type, long_name, short_name)                                \
    auto& set_##long_name(type& short_name) {                                  \
        this->long_name = &short_name;                                         \
        return *this;                                                          \
    }

#define SETTER_TPL(tpl_type, type, long_name, short_name)                      \
    tpl_type& set_##long_name(type short_name) {                               \
        this->long_name = short_name;                                          \
        return *this;                                                          \
    }

#define SETTER_TPL_PTR(tpl_type, type, long_name, short_name)                  \
    tpl_type& set_##long_name(type& short_name) {                              \
        this->long_name = &short_name;                                         \
        return *this;                                                          \
    }

#define SETTER_MOV(type, long_name, short_name)                                \
    auto& set_##long_name(type&& short_name) {                                 \
        this->long_name = short_name;                                          \
        return *this;                                                          \
    }

#define GETTER_EMBEDDED(member, variable)                                      \
    auto variable() { return this->m_##member.variable(); }

#define GETTER_PRIVATE(member)                                                 \
    auto member() { return this->m_##member; }

#define GETTER_VEC(member)                                                     \
    auto member(uint32_t index) { return this->m_##member[index]; }

#define BIT_FLAGS(size, name)                                                  \
    struct name##s : std::bitset<size> {                                       \
        name##s() : std::bitset<size>{} {}                                     \
        name##s(name enum_flag)                                                \
            : std::bitset<size>{static_cast<uint64_t>(enum_flag)} {}           \
        name##s(std::bitset<size>& usage) : std::bitset<size>{usage} {}        \
        name##s(std::bitset<size>&& usage) : std::bitset<size>{usage} {}       \
    };                                                                         \
    inline name##s operator|(name left, name right) {                          \
        return std::bitset<size>{static_cast<uint64_t>(left) |                 \
                                 static_cast<uint64_t>(right)};                \
    }                                                                          \
    inline name##s operator|(name##s left, name right) {                       \
        return left.set(static_cast<uint64_t>(right));                         \
    }

#endif
