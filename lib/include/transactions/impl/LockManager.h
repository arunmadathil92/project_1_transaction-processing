#pragma once

#include <condition_variable>
#include <mutex>
#include <unordered_map>
#include <unordered_set>

#include "storage/Types.h"

namespace tp_project::transactions::impl {

/**
 * Simple lock manager implementing Strict 2PL semantics:
 * - shared locks (readers) and exclusive locks (writer)
 * - locks are held until transaction commit/abort (strict)
 */
class LockManager {
public:
    enum class Mode { SHARED, EXCLUSIVE };

    LockManager() = default;
    ~LockManager() = default;

    // Acquire a shared lock for txn on key (blocks until granted)
    void acquire_shared(tp_project::storage::KeyType key, std::uint64_t txn_id);

    // Acquire an exclusive lock for txn on key (blocks until granted)
    void acquire_exclusive(tp_project::storage::KeyType key, std::uint64_t txn_id);

    // Release a lock held by txn on key
    void release(tp_project::storage::KeyType key, std::uint64_t txn_id);

    // Release all locks held by txn
    void release_all(std::uint64_t txn_id);

private:
    struct LockInfo {
        Mode mode{Mode::SHARED};
        std::unordered_set<std::uint64_t> holders;
        std::condition_variable_any cv;
    };

    std::mutex _mtx;
    std::unordered_map<tp_project::storage::KeyType, LockInfo> _locks;
    // keys held per txn
    std::unordered_map<std::uint64_t, std::unordered_set<tp_project::storage::KeyType>> _txn_keys;
};

} // namespace tp_project::transactions::impl