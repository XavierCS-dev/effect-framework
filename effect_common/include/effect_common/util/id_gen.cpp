#include "effect_common/util/id_gen.hpp"
#include <span>

using namespace effect::common;

// Basic linear search for now, will improve later
bool contains(std::span<uint64_t> array, uint64_t target) {
    for (auto& item : array) {
        if (item == target) {
            return true;
        }
    }
    return false;
}

uint64_t IdGenerator::next_id() {
    if (m_free_ids.empty()) {
        return m_next_id++;
    }

    auto id = m_free_ids.back();
    m_free_ids.pop_back();
    return id;
}

bool IdGenerator::free_id(uint64_t id) {
    if (id >= m_next_id) {
        return false;
    } else if (contains(m_free_ids, id)) {
        return false;
    }

    m_free_ids.emplace_back(id);
    return true;
}
