#include "effect_common/debug/logger.hpp"
#include "effect_engine/ecs/ecs.h"
#include "engine_ecs/component_data.hpp"
#include <cassert>
#include <cstdlib>
#include <cstring>

using namespace effect::engine;

ComponentData::ComponentData(std::span<EfeECSCompInfo> infos) {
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

void ComponentData::m_realloc(size_t count) {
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

void ComponentData::insert_entity(std::span<void*> components) {
    if (components.size() != m_component_arrays.size()) {
        effect::log_err("Tried to insert non matching entity into archetype",
                        std::source_location::current(), true);
    }

    if (m_length == m_capacity) {
        m_realloc(m_capacity + (m_capacity / 2));
    }

    for (size_t i = 0; i < m_component_arrays.size(); ++i) {
        memcpy(m_component_arrays[i][m_length], components[i],
               m_component_arrays[i].component_size);
    }
    ++m_length;
}

EfeECSCompIter ComponentData::get_component(EfeECSCompID id) {
    auto idx = m_component_index[id];
    auto& data = m_component_arrays[idx];
    return {data.data, m_length};
}

bool ComponentData::contains_component(EfeECSCompID id) {
    return m_component_index.contains(id);
}
