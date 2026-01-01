#include "storage/impl/ConcurrentKVStore.h"

using namespace tp_project::storage::impl;

auto ConcurrentKVStore::get(KeyType key) const noexcept -> std::optional<ValueContainer>
{
    std::shared_lock lock(_mutex);
    auto it = _kv.find(key);
    if (it == _kv.end()) return std::nullopt;
    return it->second;
}

auto ConcurrentKVStore::append(KeyType key, ValueType value) noexcept -> void
{
    std::unique_lock lock(_mutex);
    auto it = _kv.find(key);
    if (it != _kv.end()) {
        it->second.push_back(value);
    } else {
        _kv.emplace(key, ValueContainer({ value }));
    }
}