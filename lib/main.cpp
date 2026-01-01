#include "storage/impl/NaiveKVStore.h"
#include "system/EchoMessageHandler.h"
#include "system/Logger.h"
#include "system/TransactionMessageHandler.h"
#include "system/maelstrom.h"
#include "transactions/TransactionServer.h"
#include "transactions/impl/SerialScheduler.h"

auto
main() -> int
{
    using namespace tp_project;
    maelstrom::Node node;
    node.registerMessageHandler(std::make_unique<system::EchoMessageHandler>());
    logger::info("Startup");

    /* TODO
     * please initialize your key-value store and scheduler here e.g. replace
     * serial scheduler and naive store for a starter
     */
    auto scheduler = transactions::TransactionManager::makeTransactionManager<
        transactions::impl::SerialScheduler>(
        storage::KVStore::makeKVStore<storage::impl::NaiveKVStore>(),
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
