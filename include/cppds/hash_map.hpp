#pragma once
#include <cstddef>
#include <functional>
#include <list>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>
namespace cppds {
// Separate chaining. std::list owns bucket nodes; hashing/rehashing are implemented here.
template <class Key, class Value, class Hash = std::hash<Key>, class Equal = std::equal_to<Key>>
class HashMap {
    using Entry = std::pair<Key, Value>;
    std::vector<std::list<Entry>> buckets_;
    std::size_t size_ = 0;
    Hash hash_;
    Equal equal_;
    void grow() {
        if (buckets_.size() > buckets_.max_size() / 2) throw std::length_error("HashMap capacity");
        std::vector<std::list<Entry>> fresh(buckets_.size() * 2);
        // Copy first, commit last: a throwing hash/copy leaves the map unchanged.
        for (const auto& bucket : buckets_)
            for (const auto& item : bucket) fresh[hash_(item.first) % fresh.size()].push_back(item);
        buckets_.swap(fresh);
    }
public:
    explicit HashMap(std::size_t bucket_count = 8, Hash hash = Hash{}, Equal equal = Equal{})
        : buckets_(bucket_count == 0 ? 1 : bucket_count), hash_(std::move(hash)), equal_(std::move(equal)) {}
    HashMap(const HashMap&) = default;
    HashMap& operator=(const HashMap& other) {
        if (this != &other) { HashMap temporary(other); swap(temporary); }
        return *this;
    }
    // Explicitly copy-only: avoids ambiguous moved-from bucket/functor invariants.
    void swap(HashMap& other) noexcept {
        static_assert(std::is_nothrow_swappable<Hash>::value && std::is_nothrow_swappable<Equal>::value,
                      "Hash and Equal must be nothrow swappable for assignment");
        buckets_.swap(other.buckets_);
        std::swap(size_, other.size_);
        std::swap(hash_, other.hash_);
        std::swap(equal_, other.equal_);
    }
    std::size_t size() const noexcept { return size_; }
    bool empty() const noexcept { return size_ == 0; }
    std::size_t bucket_count() const noexcept { return buckets_.size(); }
    double load_factor() const noexcept { return static_cast<double>(size_) / buckets_.size(); }
    Value* find(const Key& key) {
        for (auto& item : buckets_[hash_(key) % buckets_.size()])
            if (equal_(item.first, key)) return &item.second;
        return nullptr;
    }
    const Value* find(const Key& key) const {
        for (const auto& item : buckets_[hash_(key) % buckets_.size()])
            if (equal_(item.first, key)) return &item.second;
        return nullptr;
    }
    bool contains(const Key& key) const { return find(key) != nullptr; }
    Value& at(const Key& key) {
        auto* value = find(key);
        if (!value) throw std::out_of_range("HashMap key not found");
        return *value;
    }
    const Value& at(const Key& key) const {
        auto* value = find(key);
        if (!value) throw std::out_of_range("HashMap key not found");
        return *value;
    }
    bool insert_or_assign(Key key, Value value) {
        if (auto* found = find(key)) { *found = std::move(value); return false; }
        if (size_ >= buckets_.size()) grow();
        const auto bucket = hash_(key) % buckets_.size();
        buckets_[bucket].emplace_back(std::move(key), std::move(value));
        ++size_;
        return true;
    }
    bool erase(const Key& key) {
        auto& bucket = buckets_[hash_(key) % buckets_.size()];
        for (auto it = bucket.begin(); it != bucket.end(); ++it) {
            if (equal_(it->first, key)) { bucket.erase(it); --size_; return true; }
        }
        return false;
    }
    void clear() noexcept { for (auto& bucket : buckets_) bucket.clear(); size_ = 0; }
};
}
