#ifndef EFFECT_ENGINE_COMPONENT_DATA_HPP
#define EFFECT_ENGINE_COMPONENT_DATA_HPP

#include "effect_engine/ecs/ecs.h"
#include <span>
#include <unordered_map>
#include <utility>
#include <vector>
namespace effect::engine {

struct ComponentArray {
    ComponentArray(void* data, uint32_t component_size)
        : data{data}, component_size{component_size} {}

    void* operator[](size_t index) {
        return reinterpret_cast<std::byte*>(data) + (index * component_size);
    }

    // Alignment is assumed to be the same as C
    void* data;
    size_t component_size;
};

class ComponentData {
  public:
    ComponentData(std::span<EfeEcsCompInfo> infos);
    ComponentData(const ComponentData&) = delete;
    ComponentData& operator=(const ComponentData&) = delete;
    ComponentData(ComponentData&& other)
        : m_component_arrays{std::exchange(other.m_component_arrays, {})},
          m_component_index{std::move(other.m_component_index)},
          m_reverse_map{std::move(other.m_reverse_map)},
          m_entity_index{std::move(other.m_entity_index)},
          m_length{other.m_length}, m_capacity(other.m_capacity) {}
    ComponentData& operator=(ComponentData&& other) {

        std::swap(m_component_arrays, other.m_component_arrays);
        std::swap(m_component_index, other.m_component_index);
        std::swap(m_reverse_map, other.m_reverse_map);
        std::swap(m_entity_index, other.m_entity_index);
        std::swap(m_length, other.m_length);
        std::swap(m_capacity, other.m_capacity);

        return *this;
    }
    ~ComponentData();

    bool contains_component(EfeEcsCompID id);

    EfeEcsCompIter get_component(EfeEcsCompID id);
    void insert_entity(EfeEcsEntID id, std::span<EfeEcsComp> components);
    void delete_entity(EfeEcsEntID id);
    EfeEcsEntID get_entity(uint32_t component_index);
    void remove_entity();
    void reset();
    void clear();
    uint32_t length();

  private:
    void m_realloc(uint32_t count);
    // component arrays and ids share the same index
    std::vector<ComponentArray> m_component_arrays{};
    std::unordered_map<EfeEcsCompID, uint32_t> m_component_index{};
    // Entity index corresponds to component index in component array
    std::vector<EfeEcsEntID> m_reverse_map{};
    std::unordered_map<EfeEcsEntID, uint32_t> m_entity_index{};
    uint32_t m_length{};
    uint32_t m_capacity{};
};

} // namespace effect::engine

#endif
