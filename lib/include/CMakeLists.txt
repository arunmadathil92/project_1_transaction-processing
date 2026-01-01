add_library(storage INTERFACE)

# The interface library “inherits” the object files and the usage requirements
target_include_directories(storage_obj
        PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<INSTALL_INTERFACE:include/storage>
)

target_link_libraries(storage
        INTERFACE
        $<TARGET_OBJECTS:storage_obj>
        storage_obj
)
target_include_directories(storage
        INTERFACE
        $<TARGET_PROPERTY:storage_obj,INTERFACE_INCLUDE_DIRECTORIES>
)

add_library(system INTERFACE)

# The interface library “inherits” the object files and the usage requirements
target_include_directories(system_obj
        PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<INSTALL_INTERFACE:include/system>
)

target_link_libraries(system
        INTERFACE
        $<TARGET_OBJECTS:system_obj>
        system_obj
)
target_include_directories(system
        INTERFACE
        $<TARGET_PROPERTY:system_obj,INTERFACE_INCLUDE_DIRECTORIES>
)

add_library(transactions INTERFACE)

# The interface library “inherits” the object files and the usage requirements
target_include_directories(transactions_obj
        PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<INSTALL_INTERFACE:include/transactions>
)

target_link_libraries(transactions
        INTERFACE
        $<TARGET_OBJECTS:transactions_obj>
        transactions_obj
)
target_include_directories(transactions
        INTERFACE
        $<TARGET_PROPERTY:transactions_obj,INTERFACE_INCLUDE_DIRECTORIES>
)