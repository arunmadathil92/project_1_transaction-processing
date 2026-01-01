#include "storage/impl/ConcurrentKVStore.h"
#include "system/EchoMessageHandler.h"
#include "system/Logger.h"
#include "system/TransactionMessageHandler.h"
#include "system/maelstrom.h"
#include "transactions/TransactionServer.h"
#include "transactions/impl/ParallelScheduler.h"

auto
main() -> int
{
    using namespace tp_project;
    maelstrom::Node node;
    node.registerMessageHandler(std::make_unique<system::EchoMessageHandler>());
    logger::info("Startup");

    /* Initialize the concurrent KV store and the parallel scheduler here */
    auto scheduler = transactions::TransactionManager::makeTransactionManager<
        transactions::impl::ParallelScheduler>(
        storage::KVStore::makeKVStore<storage::impl::ConcurrentKVStore>(),
        transactions::TransactionServer::makeTransactionServer());

    node.registerMessageHandler(
        std::make_unique<system::TransactionMessageHandler>(scheduler));
    node.registerInitHandler(
        [&scheduler](const std::string_view nodeId,
            const std::vector<std::string> &peers) -> bool {
            return scheduler->start(nodeId, peers);
        });
    node.run();
    return 0;
}