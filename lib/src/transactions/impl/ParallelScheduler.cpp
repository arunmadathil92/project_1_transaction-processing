#include "transactions/impl/ParallelScheduler.h"

#include "transactions/Transaction.h"
#include "transactions/Operations.h"
#include "storage/Types.h"

#include <optional>
#include <unordered_map>
#include <vector>

using namespace tp_project::transactions::impl;
using namespace tp_project::transactions;
using namespace tp_project::storage;

ParallelScheduler::ParallelScheduler(storage::KVStore::pointer &&store,
                                     TransactionServer::pointer &&srv) noexcept
    : TransactionManager(std::move(store), std::move(srv))
{
}

// Note: Transaction exposes begin()/end() iterators over vector<Operation::pointer>
auto ParallelScheduler::execute_transaction(Transaction &&tx)
    -> std::vector<std::pair<KeyType, std::optional<ValueContainer>>>
{
    using MapWrites = std::unordered_map<KeyType, std::vector<ValueType>>;
    MapWrites write_buffer;
    std::vector<std::pair<KeyType, std::optional<ValueContainer>>> results;

    const std::uint64_t txn_id = _local_txn_counter.fetch_add(1);

    // Iterate through operations
    for (auto it = tx.begin(); it != tx.end(); ++it) {
        const Operation::pointer &op_ptr = *it;
        if (!op_ptr) continue;

        switch (op_ptr->type()) {
        case Operation::Type::READ: {
            auto key = op_ptr->key();
            _locks.acquire_shared(key, txn_id);
            auto val = store->get(key);
            results.emplace_back(key, val);
            break;
        }
        case Operation::Type::APPEND: {
            auto key = op_ptr->key();
            auto v = op_ptr->value();
            _locks.acquire_exclusive(key, txn_id);
            write_buffer[key].push_back(v);
            // append returns no immediate value for the visitor; return nullopt placeholder
            results.emplace_back(key, std::nullopt);
            break;
        }
        default:
            // Unknown operation type - ignore
            break;
        }
    }

    // Commit: apply buffered writes
    for (auto &kv : write_buffer) {
        for (auto &v : kv.second) {
            store->append(kv.first, v);
        }
    }

    // release locks (strict 2PL - held until commit)
    _locks.release_all(txn_id);

    return results;
}