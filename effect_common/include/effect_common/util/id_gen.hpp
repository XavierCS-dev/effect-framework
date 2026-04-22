#ifndef EFFECT_COMMON_ID_GEN_HPP
#define EFFECT_COMMON_ID_GEN_HPP

#include <cstdint>
#include <set>
#include <vector>
namespace effect::common {

class IdGenerator {
  public:
    IdGenerator() {}
    uint64_t next_id();
    // if succeeds, returns true, if fails, returns false
    bool free_id(uint64_t id);

  private:
    std::vector<uint64_t> m_free_ids{};
    uint64_t m_next_id{};
};

} // namespace effect::common

#endif
