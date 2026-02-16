#include "effect_common/sparse_set/sparse_set.hpp"
#include <algorithm>
#include <cstring>

using namespace effect::common;

size_t SparseSet::size() { return m_packed_size; }

void* SparseSet::operator[](size_t index) {
    return (char*)(m_packed_array) + (index * m_stride);
}

void SparseSet::clear() {
    m_sparse_set.clear();
    m_reverse_map.clear();
    m_packed_size = 0;
}

std::expected<void, EffectMemoryError> SparseSet::realloc(size_t count) {
    if (m_packed_array == nullptr) {
        m_packed_array = std::aligned_alloc(m_alignment, count * m_stride);
    } else {
        void* new_packed = std::aligned_alloc(m_alignment, count * m_stride);
        if (new_packed == nullptr) {
            return std::unexpected(
                "Failed to reallocate SparseSet packed buffer");
        }
        // Using packed size as it contains the whole range of valid data
        auto copy_size = count >= m_packed_size ? m_packed_size : count;
        std::memcpy(new_packed, m_packed_array, copy_size * m_stride);
        std::swap(new_packed, m_packed_array);
        std::free(new_packed);
    }
    for (auto i = count; i < m_reverse_map.size(); ++i) {
        if (m_reverse_map[i]) {
            m_sparse_set.pop(*m_reverse_map[i]);
        }
    }
    m_packed_size = std::min(count, m_packed_size);
    m_packed_capacity = count;
    m_reverse_map.resize(count);
    return {};
}

std::expected<void, EffectMemoryError> SparseSet::reserve(size_t count) {
    if (count <= m_packed_capacity) {
        return {};
    }
    return realloc(count);
}

std::optional<void*> SparseSet::get(GenIndex index) {
    return m_sparse_set.get(index).and_then(
        [&](auto val) { return std::make_optional((*this)[val]); });
}

std::optional<GenIndex> SparseSet::insert(void* item) {
    if (m_packed_size == m_packed_capacity) {
        if (!realloc(m_packed_capacity + (m_packed_capacity / 2) + 1)) {
            return std::nullopt;
        }
    }
    memcpy((*this)[m_packed_size], item, m_item_bytes);
    auto idx = m_sparse_set.insert(m_packed_size);
    // Because reverse map is resized with realloc, it will always have the same
    // number of elements as packed array capacity which is > packed array size,
    // therefore no need to check if it is big enough
    m_reverse_map[m_packed_size] = idx;
    m_packed_size += 1;
    return idx;
}

void SparseSet::pop(GenIndex index) {
    auto pos_opt = m_sparse_set.get(index);
    if (!pos_opt) {
        return;
    }
    auto pos = (*pos_opt).get();
    // If pos and end are equal, memcpy with overlapping data is UB
    if (pos != m_packed_size - 1) {
        auto* current_dat = (*this)[pos];
        auto* end_dat = (*this)[m_packed_size - 1];
        memcpy(current_dat, end_dat, m_item_bytes);
        auto end_idx = *m_reverse_map[m_packed_size - 1];
        auto& end_pos = (*m_sparse_set.get(end_idx)).get();
        end_pos = pos;
        m_reverse_map[pos] = end_idx;
    }
    m_reverse_map[m_packed_size - 1] = std::nullopt;
    m_packed_size -= 1;
    m_sparse_set.pop(index);
}
