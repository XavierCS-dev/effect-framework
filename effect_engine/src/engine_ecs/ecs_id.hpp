#ifndef EFFECT_ENGINE_ECS_ID_HPP
#define EFFECT_ENGINE_ECS_ID_HPP

#include <cstdint>
#include <deque>

namespace effect::engine {

class IdGenerator {
  public:
    uint32_t get_id();
    void return_id(uint32_t id);

  private:
    std::deque<uint32_t> m_free_ids{};
    // The next available ID, so use postfix ++
    uint32_t next_id{0};
};

} // namespace effect::engine

#endif
