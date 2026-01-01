#include "storage/KVStore.h"
#include "transactions/TransactionManager.h"
#include "transactions/TransactionServer.h"

#include <algorithm>

namespace tp_project::transactions {
TransactionManager::TransactionManager(storage::KVStore::pointer &&store,
    TransactionServer::pointer &&srv) noexcept
    : _id(-1)
    , store { std::move(store) }
    , _server { std::move(srv) }
{
}

auto
TransactionManager::peers() const
    -> const std::unordered_map<system::Peer::id, system::Peer::pointer> &
{
    return _server->peers();
}
auto
TransactionManager::start(const std::string_view nodeID,
    const std::vector<std::string> &peers) -> bool
{
    const auto to_int = nodeID.substr(1);
    if (std::from_chars(to_int.data(), to_int.data() + to_int.size(), this->_id)
            .ec != std::errc { }) {
        throw std::invalid_argument("Invalid node ID");
    }

    std::shared_ptr parsedPeers = std::make_unique<std::vector<system::Peer::id>>();
    std::ranges::transform(peers, std::back_inserter(*parsedPeers),
        [](const auto &peer_) -> auto {
            const auto to_int = peer_.substr(1);
            system::Peer::id pid;
            if (std::from_chars(to_int.data(), to_int.data() + to_int.size(),
                    pid)
                    .ec != std::errc { }) {
                throw std::invalid_argument("Invalid node ID");
            }
            return pid;
        });
    server_future = std::async(
        [&,parsedPeers]() -> void { _server->startup(_id, *parsedPeers); });
    return true;
}

auto
TransactionManager::server() const -> const TransactionServer &
{
    return *this->_server;
}
}