#pragma once

#include <bits/unique_ptr.h>
#include <boost/json.hpp>

#include "transactions/Operations.h"

#include <memory>
#include <vector>
namespace tp_project::transactions {
class Transaction {
    std::vector<Operation::pointer> ops;

public:
    Transaction(Transaction &) = delete;

    explicit Transaction(const boost::json::array &transaction);

    Operation::pointer &operator[](int64_t idx);

    auto begin() { return ops.begin(); }

    auto end() { return ops.end(); }
};
}