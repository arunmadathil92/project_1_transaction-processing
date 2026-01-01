# Add implementation sources for transactions to the existing transactions_obj object library
# transactions_obj is defined in ../CMakeLists.txt
target_sources(transactions_obj PRIVATE
    impl/LockManager.cpp
    impl/ParallelScheduler.cpp
    impl/TwoPhaseCommit.cpp
)
# Install headers are handled by the include interface library; no install commands here.