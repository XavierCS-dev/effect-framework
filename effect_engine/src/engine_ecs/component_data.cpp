#include "effect_common/debug/debug.hpp"
#include "effect_common/debug/logger.hpp"
#include "effect_engine/ecs/ecs.h"
#include "engine_ecs/component_data.hpp"
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <format>
#include <print>

using namespace effect::engine;

/* ComponentData::ComponentData(std::span<EfeEcsCompInfo> infos) {
    for (size_t i = 0; i < infos.size(); ++i) {
        auto& info = infos[i];
        void* data = malloc(info.size * 2);
        m_component_arrays.emplace_back(data, info.size);
        m_component_index[info.id] = i;
    }
    m_capacity = 2;
    m_length = 0;
}

*/
ComponentData::~ComponentData() {
    for (auto& component : m_component_arrays) {
        if (component.data != nullptr) {
            free(component.data);
        }
    }
}
/*

void ComponentData::m_realloc(uint32_t count) {
    // Reallocs should abort the program here as it is in a tight loop
    [[unlikely]]
    if (m_component_arrays.size() == 0) {
        effect::log_err("Attempted to use a moved from component data",
                        std::source_location::current(), true);
    } else {
        for (auto& component : m_component_arrays) {
            void* new_data = std::malloc(count * component.component_size);
            if (new_data == nullptr) {
                effect::log_err("Failed to reallocate component data memory",
                                std::source_location::current(), true);
            }

            auto copy_size = count >= m_length ? m_length : count;
            std::memcpy(new_data, component.data,
                        copy_size * component.component_size);
            std::swap(component.data, new_data);
            std::free(new_data);
            new_data = nullptr;
            m_capacity = count;
        }
    }
}

void ComponentData::insert_entity(EfeEcsEntID id,
                                  std::span<EfeEcsComp> components) {
    if (components.size() != m_component_arrays.size()) {
        effect::log_err("Tried to insert non matching entity into archetype",
                        std::source_location::current(), true);
    }

    if (m_length == m_capacity) {
        m_realloc(m_capacity + (m_capacity / 2) + 1);
    }

    // It is assumed the component array components and the void* span of
    // components are in the same ascending order with respect to their IDs.
    for (size_t i = 0; i < m_component_arrays.size(); ++i) {
        memcpy(m_component_arrays[i][m_length], components[i].data,
               m_component_arrays[i].component_size);
    }

    m_entity_index.insert({id, m_length});
    m_reverse_map.push_back(id);
    m_length += 1;
}

void ComponentData::delete_entity(EfeEcsEntID id) {
    if (!m_entity_index.contains(id)) {
        effect::log_err(
            std::format(
                "Tried to remove entity {} from a component data it was not in",
                id),
            std::source_location::current(), true);
    }
    auto idx = m_entity_index[id];

    if (idx != m_length - 1) {
        for (size_t i = 0; i < m_component_arrays.size(); ++i) {
            auto& component = m_component_arrays[i];
            memcpy(component[idx], component[m_length - 1],
                   component.component_size);
        }
        m_reverse_map[idx] = m_reverse_map.back();
        m_reverse_map.pop_back();
        m_entity_index[m_reverse_map[idx]] = idx;
    } else {
        m_reverse_map.pop_back();
    }

    m_entity_index.erase(id);
    m_length -= 1;
}

EfeEcsCompIter ComponentData::get_component(EfeEcsCompID id) {
#ifndef NDEBUG
    effect::verify(
        m_component_index.contains(id), std::source_location::current(),
        std::format("Entity does not contain component with id: {}", id));
#endif
    auto idx = m_component_index[id];
    auto& data = m_component_arrays[idx];
    return {data.data, m_length};
}

bool ComponentData::contains_component(EfeEcsCompID id) {
    return m_component_index.contains(id);
}

EfeEcsEntID ComponentData::get_entity(uint32_t component_index) {
    effect::verify(component_index < m_reverse_map.size(),
                   std::source_location::current(),
                   "Invalid component index provided");

    return m_reverse_map[component_index];
}

void ComponentData::clear() {
    m_component_index.clear();
    m_reverse_map.clear();
    m_entity_index.clear();
    m_length = 0;
}

void ComponentData::reset() {
    clear();
    for (auto& array : m_component_arrays) {
        array.data = realloc(array.data, array.component_size * 2);
    }
    m_capacity = 2;
}

uint32_t ComponentData::length() { return m_length; } */
