#include "transactions/Operations.h"
#include "transactions/Transaction.h"

namespace tp_project::transactions {
Transaction::Transaction(const boost::json::array &transaction)
{
    for (const auto &operation : transaction) {
        ops.emplace_back(Operation::makeOperation(operation.as_array()));
    }
}
auto
Transaction::operator[](const int64_t idx) -> std::unique_ptr<Operation> &
{
    return ops.at(idx);
}
}