#pragma once

#include "transactions/TransactionManager.h"
#include "transactions/Transaction.h"
#include "storage/KVStore.h"

#include "transactions/impl/LockManager.h"

#include <atomic>
#include <optional>
#include <vector>

namespace tp_project::transactions::impl {

/**
 * ParallelScheduler: a simple S2PL scheduler implementing
 * TransactionManager::execute_transaction using the project's Operation classes.
 *
 * - acquires locks per operation
 * - keeps write-buffer for appends and applies at commit
 * - releases locks on commit/abort (strict 2PL)
 */
class ParallelScheduler : public tp_project::transactions::TransactionManager {
public:
    using Base = tp_project::transactions::TransactionManager;
    using KeyType = tp_project::storage::KeyType;
    using ValueContainer = tp_project::storage::ValueContainer;
    using ValueType = tp_project::storage::ValueType;

    ParallelScheduler(storage::KVStore::pointer &&store,
                      TransactionServer::pointer &&srv) noexcept;

    ~ParallelScheduler() override = default;

    auto execute_transaction(Transaction &&tx)
        -> std::vector<std::pair<KeyType, std::optional<ValueContainer>>> override;

private:
    LockManager _locks;
    std::atomic<std::uint64_t> _local_txn_counter{1};
};

} // namespace tp_project::transactions::impl