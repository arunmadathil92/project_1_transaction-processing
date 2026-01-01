#include <boost/asio.hpp>
#include <boost/core/ignore_unused.hpp>

#include "system/JSONMessage.h"
#include "system/Logger.h"
#include "transactions/TransactionServer.h"

#include <algorithm>
#include <iterator>
#include <ranges>

namespace tp_project::transactions {
TransactionServer::TransactionServer()
    : server_port(0)
    , nodeID { std::numeric_limits<system::Peer::id>().max() }
    , work { boost::asio::make_work_guard(context_) }
    , _pool(NUM_THREADS)
{
}
TransactionServer::~TransactionServer()
{
    logger::info("Stopping Server on Node {}", nodeID);
    stopped = true;
    if (acceptor_ && acceptor_->is_open()) {
        boost::system::error_code ec;
        boost::ignore_unused(acceptor_->close(ec));
        if (ec) {
            boost::asio::detail::throw_error(ec);
        }
    }
    work.reset();
    context_.stop();

    _pool.join();
}
void
TransactionServer::startup(const system::Peer::id id,
    const std::vector<system::Peer::id> peers)
{
    std::call_once(startup_flag, [&]() -> void {
        nodeID = id;
        server_port = BASE_PORT_RANGE_START + nodeID;

        logger::info("Starting Server on port {}", server_port);
        try {
            acceptor_ =
                std::make_unique<boost::asio::ip::tcp::acceptor>(context_,
                    boost::asio::ip::tcp::endpoint(
                        boost::asio::ip::address::from_string(SERVER_IP),
                        server_port));
            acceptor_->set_option(
                boost::asio::ip::tcp::acceptor::reuse_address(true));
            assert(std::in_range<int>(peers.size()));
            acceptor_->listen(peers.size());
        } catch (const boost::system::system_error &err) {
            logger::error("Error starting listening on port {}. Exception: {}",
                server_port, err.what());
            throw;
        }
        start_accept();

        for (auto peer : peers) {
            peers_.emplace(peer,
                std::make_shared<system::Peer>(nodeID, peer, context_));
        }
        // Run io_context on each thread in the thread pool
        for (size_t i = 0; i < NUM_THREADS; ++i) {
            boost::asio::post(_pool, [&]() -> void { context_.run(); });
        }
    });
}

void
TransactionServer::send(const system::Peer::id peerID,
    const boost::json::value &message) const
{
    peers_.at(peerID)->send(message);
}

void
TransactionServer::broadcast(const boost::json::value &message)
{
    std::ranges::for_each(peers_ | std::views::keys,
        [&](const auto peer) -> void { return send(peer, message); });
}

auto
TransactionServer::receive(const system::Peer::id peerID)
    -> std::future<system::JSONMessage>
{
    return boost::asio::co_spawn(context_, peers_[peerID]->receive(),
        boost::asio::use_future);
}

auto
TransactionServer::async_receive(const system::Peer::id peerID)
    -> boost::asio::awaitable<system::JSONMessage>
{
    co_return co_await peers_[peerID]->receive();
}

void
TransactionServer::start_accept()
{
    auto server_socket = std::make_shared<boost::asio::ip::tcp::socket>(
        boost::asio::make_strand(context_));
    acceptor_->async_accept(*server_socket,
        [this, server_socket](const std::error_code ec) -> void {
            if (!ec) {
                const system::Peer::id client = read_new_conn(*server_socket);
                logger::info("Accept incoming connection from n{} on node n{}", client, nodeID);
                peers_[client]->setup_incoming(
                    std::make_unique<boost::asio::ip::tcp::socket>(
                        std::move(*server_socket)));
                if (acceptor_ && acceptor_->is_open()) {
                    start_accept();
                }
            } else if (ec.value() != boost::asio::error::operation_aborted && ec.value() != boost::asio::error::bad_descriptor) {
                boost::asio::detail::throw_error(ec);
            }
        });
}
system::Peer::id
TransactionServer::read_new_conn(
    boost::asio::ip::tcp::socket &server_socket) const
{
    uint32_t response_len_be = 0;
    server_socket.read_some(
        boost::asio::buffer(&response_len_be, sizeof(response_len_be)));

    const uint32_t response_len = ntohl(response_len_be);
    std::vector<char> payload_buf(response_len);
    server_socket.read_some(boost::asio::buffer(payload_buf));

    if (auto [src, dest, body] = system::JSONMessage::parse(
            { payload_buf.data(), payload_buf.size() });
        dest == nodeID && body.at("type") == "connect") {
        return src;
    }

    throw std::logic_error("Received invalid message on init");
}
}