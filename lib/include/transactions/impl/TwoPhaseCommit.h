#pragma once

#include <vector>
#include <cstdint>

#include "transactions/TransactionManager.h"

namespace tp_project::transactions::impl {

/**
 * Thin 2PC helper. It is intentionally minimal: actual networking and durable
 * prepare/decision logging must be integrated using TransactionServer/Peer.
 */
class TwoPhaseCommit {
public:
    TwoPhaseCommit() = delete;

    // Run 2PC among local TransactionManager pointers and local tx ids.
    // This function assumes local-only invocation; integrate messaging for real distribution.
    static bool run_2pc(const std::vector<tp_project::transactions::TransactionManager *> &participants,
                        const std::vector<std::uint64_t> &local_txids);
};

} // namespace tp_project::transactions::impl