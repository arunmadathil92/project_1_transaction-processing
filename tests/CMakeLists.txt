target_sources(transaction_server_tests PUBLIC client_server_test.cpp)

target_link_libraries(transaction_server_tests
        PRIVATE
        Boost::asio Boost::json Boost::thread Boost::log Boost::unit_test_framework system transactions storage
)