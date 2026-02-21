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

    void* data;
    // assume C alignment?``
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
          m_length{other.m_length}, m_capacity(other.m_capacity) {}
    ComponentData& operator=(ComponentData&& other) {

        std::swap(m_component_arrays, other.m_component_arrays);
        std::swap(m_component_index, other.m_component_index);
        std::swap(m_length, other.m_length);
        std::swap(m_capacity, other.m_capacity);

        return *this;
    }
    ~ComponentData();

    bool contains_component(EfeEcsCompID id);

    EfeEcsCompIter get_component(EfeEcsCompID id);
    void insert_entity(EfeEcsEntID id, std::span<EfeEcsComp> components);
    void remove_entity();

  private:
    void m_realloc(uint32_t count);
    // component arrays and ids share the same index
    std::vector<ComponentArray> m_component_arrays{};
    std::unordered_map<EfeEcsCompID, uint32_t> m_component_index{};
    std::unordered_map<EfeEcsEntID, uint32_t> m_entity_index{};
    uint32_t m_length{};
    uint32_t m_capacity{};
};

} // namespace effect::engine

#endif
