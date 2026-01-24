#ifndef EFFECT_COMMON_UTIL_MACROS_HPP
#define EFFECT_COMMON_UTIL_MACROS_HPP

#define COMMA ,

#define SETTER(type, long_name, short_name)                                    \
    template <typename Self>                                                   \
    Self&& set_##long_name(this Self&& self, type short_name) {                \
        self.long_name = short_name;                                           \
        return self;                                                           \
    }

#define SETTER_EMBEDDED(type, member, long_name, short_name)                   \
    template <typename Self>                                                   \
    Self&& set_##long_name(this Self&& self, type short_name) {                \
        self.m_##member.long_name = short_name;                                \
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
    auto member() const { return this->m_##member; }

#define GETTER_REF(member)                                                     \
    auto& member() const { return this->m_##member; }

#define GETTER_REF_MUT(member)                                                 \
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
    auto variable() const { return this->m_##member.variable(); }

#define GETTER_EMBEDDED_PUB(member, variable)                                  \
    auto variable() const { return this->m_##member.variable; }

#define GETTER_PRIVATE(member)                                                 \
    auto member() const { return this->m_##member; }

#define GETTER_VEC(member)                                                     \
    auto member(uint32_t index) { return this->m_##member[index]; }

#ifndef NDEBUG
#define CHECK_OPTIONAL(optional_var) assert(optional_var.has_value())
#else
#define CHECK_OPTIONAL(optional_var)                                           \
    do {                                                                       \
    } while (0)
#endif

#endif
