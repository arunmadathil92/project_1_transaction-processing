#include "storage/impl/NaiveKVStore.h"

namespace tp_project::storage::impl {
auto
NaiveKVStore::get(const KeyType key) const noexcept
    -> std::optional<ValueContainer>
{
    if (kv.contains(key)) {
        return kv.at(key);
    }
    return std::nullopt;
}

void
NaiveKVStore::append(KeyType key, ValueType value) noexcept
{
    if (kv.contains(key)) {
        kv.at(key).push_back(value);
    } else {
        kv.emplace(key, ValueContainer({ value }));
    }
}
}