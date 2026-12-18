#pragma once
#include <cstddef>
#include <functional>
#include <list>
#include <stdexcept>
#include <unordered_map>
#include <utility>
namespace cppds {
// Composition example: list order + hash lookup gives average O(1) cache operations.
template <class Key, class Value, class Hash = std::hash<Key>>
class LRUCache {
    using Entries = std::list<std::pair<Key, Value>>;
    using Iterator = typename Entries::iterator;
    std::size_t capacity_;
    Entries entries_; // Most recently used at the front.
    std::unordered_map<Key, Iterator, Hash> index_;
public:
    explicit LRUCache(std::size_t capacity) : capacity_(capacity) {
        if (capacity_ >= index_.max_size()) throw std::length_error("LRUCache capacity");
        index_.reserve(capacity_ + 1); // One temporary extra entry before eviction.
    }
    // A default copy would leave index iterators pointing into the ORIGINAL list.
    LRUCache(const LRUCache&) = delete;
    LRUCache& operator=(const LRUCache&) = delete;
    LRUCache(LRUCache&&) = delete;
    LRUCache& operator=(LRUCache&&) = delete;
    std::size_t size() const noexcept { return entries_.size(); }
    std::size_t capacity() const noexcept { return capacity_; }
    bool empty() const noexcept { return entries_.empty(); }
    Value* get(const Key& key) {
        auto found = index_.find(key);
        if (found == index_.end()) return nullptr;
        entries_.splice(entries_.begin(), entries_, found->second);
        return &found->second->second;
    }
    const Value* peek(const Key& key) const {
        const auto found = index_.find(key);
        return found == index_.end() ? nullptr : &found->second->second;
    }
    void put(Key key, Value value) {
        if (capacity_ == 0) return;
        auto found = index_.find(key);
        if (found != index_.end()) {
            found->second->second = std::move(value);
            entries_.splice(entries_.begin(), entries_, found->second);
            return;
        }
        // Constructor reservation keeps the victim's iterator valid during insertion.
        const bool evict = entries_.size() == capacity_;
        auto victim = evict ? index_.find(entries_.back().first) : index_.end();
        entries_.emplace_front(std::move(key), std::move(value));
        try { index_.emplace(entries_.front().first, entries_.begin()); }
        catch (...) { entries_.pop_front(); throw; }
        if (evict) { index_.erase(victim); entries_.pop_back(); }
    }
    bool erase(const Key& key) {
        auto found = index_.find(key);
        if (found == index_.end()) return false;
        entries_.erase(found->second); index_.erase(found);
        return true;
    }
    void clear() noexcept { index_.clear(); entries_.clear(); }
};
}
