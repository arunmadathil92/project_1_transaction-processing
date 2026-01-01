add_library(system_obj OBJECT
        EchoMessageHandler.cpp
        maelstrom.cpp
        TransactionMessageHandler.cpp
        Peer.cpp
)

target_link_libraries(system_obj PRIVATE Boost::asio Boost::json Boost::log)