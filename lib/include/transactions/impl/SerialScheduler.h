#pragma once
#include "transactions/TransactionManager.h"

#include <utility>
#include <vector>

namespace tp_project {
namespace storage {
class KVStore;
}
namespace transactions {
class TransactionServer;

namespace impl {
class SerialScheduler final : public TransactionManager {
    using TransactionManager::store;
    std::mutex mtx { };

public:
    using TransactionManager::TransactionManager;

    /**
     * This function must be thread-safe, it is the entry point for incoming
     * transactions. Its function is to execute the incoming transaction and
     * return the read values in relative order within the transaction. If the
     * read key does not exist, an empty optional is used, otherwise the
     * optional contains the read array.Results of executed writes are not
     * returned. This is an implementation of a serial scheduler you can take as
     * reference for your own non-serial scheduler. Serialization happens
     * through the mutex allowing only one transaction at a time to proceed.
     * @param tx Transaction object containing all operations to execute
     * @return result values of executed reads
     */
    auto execute_transaction(Transaction &&tx) -> std::vector<
        std::pair<KeyType, std::optional<ValueContainer>>> override;
};
}
}
}