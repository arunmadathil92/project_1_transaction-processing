#include "transactions/Operations.h"
#include "transactions/Transaction.h"
#include "transactions/impl/NaiveOpExecutor.h"
#include "transactions/impl/SerialScheduler.h"

namespace tp_project::transactions::impl {
auto
SerialScheduler::execute_transaction(Transaction &&tx)
    -> std::vector<std::pair<KeyType, std::optional<ValueContainer>>>
{
    std::vector<std::pair<KeyType, std::optional<ValueContainer>>> res { };
    const std::scoped_lock lock(mtx);
    auto visitor = NaiveOpExecutor(this->store);
    for (const auto &op : tx) {
        op->Accept(&visitor);
        if (op->type() == Operation::Type::READ) {
            res.emplace_back(op->key(), visitor.result());
        }
    }
    return res;
}
}