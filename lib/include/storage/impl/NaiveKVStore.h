#pragma once
#include "storage/KVStore.h"
#include "storage/Types.h"
#include <unordered_map>

namespace tp_project::storage::impl {
class NaiveKVStore final : public KVStore {
    std::unordered_map<KeyType, ValueContainer> kv;

public:
    NaiveKVStore() noexcept = default;
    ~NaiveKVStore() override = default;

    [[nodiscard]] auto get(KeyType key) const noexcept
        -> std::optional<ValueContainer> override;

    auto append(KeyType key, ValueType value) noexcept -> void override;
};
}