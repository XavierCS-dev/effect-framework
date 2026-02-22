#include "effect_common/debug/logger.hpp"
#include "effect_engine/ecs/ecs.h"
#include "engine_ecs/component_data.hpp"
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <print>

using namespace effect::engine;

ComponentData::ComponentData(std::span<EfeEcsCompInfo> infos) {
    for (size_t i = 0; i < infos.size(); ++i) {
        auto& info = infos[i];
        void* data = malloc(info.size * 2);
        m_component_arrays.emplace_back(data, info.size);
        m_component_index[info.id] = i;
    }
    m_capacity = 2;
    m_length = 0;
}

ComponentData::~ComponentData() {
    for (auto& component : m_component_arrays) {
        if (component.data != nullptr) {
            free(component.data);
        }
    }
}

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
        m_realloc(m_capacity + (m_capacity / 2));
    }

    // It is assumed the component array components and the void* span of
    // components are in the same ascending order with respect to their IDs.
    for (size_t i = 0; i < m_component_arrays.size(); ++i) {
        memcpy(m_component_arrays[i][m_length], components[i].data,
               m_component_arrays[i].component_size);
    }

    m_entity_index[id] = m_length;
    m_length += 1;
}

EfeEcsCompIter ComponentData::get_component(EfeEcsCompID id) {
    auto idx = m_component_index[id];
    auto& data = m_component_arrays[idx];
    return {data.data, m_length};
}

bool ComponentData::contains_component(EfeEcsCompID id) {
    return m_component_index.contains(id);
}
