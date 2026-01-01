# Add ConcurrentKVStore implementation to the storage object target.
# storage_obj should be defined by the parent CMake files; add source to it.
target_sources(storage_obj PRIVATE
    impl/ConcurrentKVStore.cpp
)