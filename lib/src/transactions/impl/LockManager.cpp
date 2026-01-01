#include "transactions/impl/LockManager.h"

using namespace tp_project::transactions::impl;
using tp_project::storage::KeyType;

void LockManager::acquire_shared(KeyType key, std::uint64_t txn_id)
{
    std::unique_lock<std::mutex> lk(_mtx);
    auto &info = _locks[key];
    // Wait while there is an exclusive lock held by someone else
    info.cv.wait(lk, [&]() {
        if (info.holders.empty()) return true;
        if (info.mode == Mode::SHARED) return true;
        // exclusive and holder may be the same txn_id -> allow reentrant
        if (info.mode == Mode::EXCLUSIVE && info.holders.size() == 1 && info.holders.count(txn_id)) return true;
        return false;
    });
    // grant shared
    info.mode = Mode::SHARED;
    info.holders.insert(txn_id);
    _txn_keys[txn_id].insert(key);
}

void LockManager::acquire_exclusive(KeyType key, std::uint64_t txn_id)
{
    std::unique_lock<std::mutex> lk(_mtx);
    auto &info = _locks[key];
    info.cv.wait(lk, [&]() {
        if (info.holders.empty()) return true;
        // if only this txn holds a shared lock, allow upgrade to exclusive
        if (info.holders.size() == 1 && info.holders.count(txn_id) && info.mode == Mode::SHARED) return true;
        return false;
    });
    info.mode = Mode::EXCLUSIVE;
    info.holders.clear();
    info.holders.insert(txn_id);
    _txn_keys[txn_id].insert(key);
}

void LockManager::release(KeyType key, std::uint64_t txn_id)
{
    std::unique_lock<std::mutex> lk(_mtx);
    auto it = _locks.find(key);
    if (it == _locks.end()) return;
    it->second.holders.erase(txn_id);
    if (it->second.holders.empty()) {
        _locks.erase(it);
    }
    auto tkit = _txn_keys.find(txn_id);
    if (tkit != _txn_keys.end()) {
        tkit->second.erase(key);
        if (tkit->second.empty()) _txn_keys.erase(tkit);
    }
    // notify waiters if lock entry exists or was removed
    if (auto pit = _locks.find(key); pit != _locks.end()) {
        pit->second.cv.notify_all();
    }
}

void LockManager::release_all(std::uint64_t txn_id)
{
    std::unique_lock<std::mutex> lk(_mtx);
    auto it = _txn_keys.find(txn_id);
    if (it == _txn_keys.end()) return;
    for (auto key : it->second) {
        auto lit = _locks.find(key);
        if (lit != _locks.end()) {
            lit->second.holders.erase(txn_id);
            if (lit->second.holders.empty()) _locks.erase(lit);
        }
    }
    _txn_keys.erase(it);
    // notify all remaining waiters (coarse)
    for (auto &p : _locks) p.second.cv.notify_all();
}