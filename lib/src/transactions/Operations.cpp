#include "transactions/OperationExecutor.h"
#include "transactions/Operations.h"

#include <memory>

namespace tp_project::transactions {
auto
Operation::parse_type(const boost::json::array &operation) -> Type
{
    const auto type =
        operation.at(static_cast<long unsigned int>(OpFields::OP)).as_string();
    if (type.compare("r") == 0) {
        return Type::READ;
    }
    if (type.compare("append") == 0) {
        return Type::APPEND;
    }
    throw std::logic_error("Unknown type");
}

auto
Operation::makeOperation(const boost::json::array &operation) -> pointer
{
    const KeyType key = operation.at(static_cast<size_t>(OpFields::KEY)).as_int64();

    switch (parse_type(operation)) {
    case Type::READ: {
        assert(operation.at(static_cast<size_t>(OpFields::VALUE)).is_null());
        return std::make_unique<ReadOp>(key);
    }
    case Type::APPEND: {
        const auto val = operation.at(static_cast<size_t>(OpFields::VALUE)).as_int64();
        return std::make_unique<AppendOp>(key, val);
    }
    default:
        throw std::logic_error("Invalid operation type");
    }
}

void
ReadOp::Accept(OperationExecutor *visitor) const
{
    visitor->visitReadOp(this);
}

void
AppendOp::Accept(OperationExecutor *visitor) const
{
    visitor->visitAppendOp(this);
}
}