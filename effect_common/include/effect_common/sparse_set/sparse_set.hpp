#ifndef EFFECT_COMMON_SPARSE_SET_HPP
#define EFFECT_COMMON_SPARSE_SET_HPP

#include "effect_common/debug/logger.hpp"
#include "effect_common/gen_vec/gen_vec.hpp"
#include <cstddef>
#include <expected>
#include <format>
#include <optional>

#include "effect_common/debug/error.hpp"

namespace effect::common {

// TODO: Replace runtime errors with fatal effect log
class SparseSet {
  public:
    /// Item bytes should include padding of the structure!
    SparseSet(size_t item_bytes, size_t alignment = 0)
        : m_alignment{alignment == 0 ? alignof(std::max_align_t) : alignment},
          m_item_bytes{item_bytes} {
        alignment = m_alignment;
        if ((alignment & (alignment - 1)) != 0) {
            effect::log_err(
                std::format("Alignment {} is not a power of 2!", alignment),
                std::source_location::current(), true);
        }
        if (item_bytes == 0) {
            effect::log_err(
                "Tried to initialise SparseSet with item bytes size of 0",
                std::source_location::current(), true);
        }
        m_stride = (item_bytes + (alignment - 1)) & -alignment;
    }

    // Sort these out later
    SparseSet(const SparseSet&) = delete;
    SparseSet& operator=(const SparseSet&) = delete;
    SparseSet(SparseSet&& other)
        : m_sparse_set{std::move(other.m_sparse_set)},
          m_reverse_map{std::move(other.m_reverse_map)},
          m_packed_array{std::exchange(other.m_packed_array, nullptr)},
          m_packed_size{std::exchange(other.m_packed_size, 0)},
          m_packed_capacity{std::exchange(other.m_packed_capacity, 0)},
          m_alignment{other.m_alignment}, m_stride{other.m_stride},
          m_item_bytes{other.m_item_bytes} {}
    SparseSet& operator=(SparseSet&& other) {
        m_sparse_set = std::move(other.m_sparse_set);
        m_reverse_map = std::move(other.m_reverse_map);
        std::swap(m_packed_array, other.m_packed_array);
        if (other.m_packed_array != nullptr) {
            std::free(other.m_packed_array);
            other.m_packed_array = nullptr;
        }
        m_packed_size = std::exchange(other.m_packed_size, 0);
        m_packed_capacity = std::exchange(other.m_packed_capacity, 0);
        m_alignment = other.m_alignment;
        m_stride = other.m_stride;
        m_item_bytes = other.m_item_bytes;
        return *this;
    }

    ~SparseSet() {
        if (m_packed_array != nullptr) {
            std::free(m_packed_array);
        }
    }

    // These conditionals end up propagating to to inserts, which is bad
    std::expected<void, EffectMemoryError> reserve(size_t count);
    std::expected<void, EffectMemoryError> realloc(size_t count);
    size_t size();
    // item is assumed to be the size originally passed to sparse set
    [[nodiscard]]
    std::optional<GenIndex> insert(void* item);
    [[nodiscard]]
    std::optional<void*> get(GenIndex index);
    void pop(GenIndex index);
    void clear();

    /// There is no bounds checking here, and it is the responsibility of the
    /// user to cast this back to the correct type with the correct alignment.
    /// This overload
    // also iterates over the packed array!
    void* operator[](size_t packed_index);

  private:
    GenVec<size_t> m_sparse_set{};
    std::vector<std::optional<GenIndex>> m_reverse_map{};
    void* m_packed_array{nullptr};
    size_t m_packed_size{0};
    size_t m_packed_capacity{0};
    size_t m_alignment{};
    size_t m_stride{};
    // Used when copying data
    size_t m_item_bytes{};
};

} // namespace effect::common

#endif
