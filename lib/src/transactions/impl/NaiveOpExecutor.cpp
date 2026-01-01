#include "storage/KVStore.h"
#include "transactions/Operations.h"
#include "transactions/impl/NaiveOpExecutor.h"

#include <utility>
namespace tp_project::transactions::impl {
NaiveOpExecutor::NaiveOpExecutor(storage::KVStore::pointer storage) noexcept
    : store(std::move(storage))
{
}

void
NaiveOpExecutor::visitReadOp(const ReadOp *readOp)
{
    const auto key = readOp->key();
    opResult = store->get(key);
}

void
NaiveOpExecutor::visitAppendOp(const AppendOp *appendOp)
{
    store->append(appendOp->key(), appendOp->value());
    opResult = std::nullopt;
}

auto
NaiveOpExecutor::result() -> std::optional<ValueContainer>
{
    return opResult;
}
}