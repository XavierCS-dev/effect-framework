#include "engine_ecs/ecs_id.hpp"

using namespace effect::engine;

uint32_t IdGenerator::get_id() {
    if (!m_free_ids.empty()) {
        auto id = m_free_ids.front();
        m_free_ids.pop_front();
        return id;
    }
    // next id is the next free id, so we return the value, then increment it.
    return next_id++;
}
void IdGenerator::return_id(uint32_t id) { m_free_ids.emplace_back(id); }
