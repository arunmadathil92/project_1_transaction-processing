#pragma once

#include "storage/KVStore.h"
#include "storage/Types.h"

#include <shared_mutex>
#include <unordered_map>

namespace tp_project::storage::impl {

/**
 * ConcurrentKVStore: simple thread-safe in-memory KV store.
 * For the project: append and get operations only.
 */
class ConcurrentKVStore final : public KVStore {
public:
    ConcurrentKVStore() = default;
    ~ConcurrentKVStore() override = default;

    [[nodiscard]] auto get(KeyType key) const noexcept -> std::optional<ValueContainer> override;
    auto append(KeyType key, ValueType value) noexcept -> void override;

private:
    mutable std::shared_mutex _mutex;
    std::unordered_map<KeyType, ValueContainer> _kv;
};

} // namespace tp_project::storage::impl