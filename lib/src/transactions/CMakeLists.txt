add_library(transactions_obj OBJECT
        Operations.cpp Transaction.cpp
        TransactionManager.cpp
        TransactionServer.cpp
)
add_subdirectory(impl)
target_link_libraries(transactions_obj PRIVATE Boost::asio Boost::json Boost::log)