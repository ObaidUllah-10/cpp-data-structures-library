#pragma once
#include <cstddef>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>
namespace cppds {
class DisjointSet {
    std::vector<std::size_t> parent_, sizes_;
    std::size_t components_;
    void check(std::size_t item) const {
        if (item >= parent_.size()) throw std::out_of_range("DisjointSet index");
    }
public:
    explicit DisjointSet(std::size_t count) : parent_(count), sizes_(count, 1), components_(count) {
        std::iota(parent_.begin(), parent_.end(), std::size_t{0});
    }
    DisjointSet(const DisjointSet&) = default;
    DisjointSet(DisjointSet&& other) noexcept : components_(0) { swap(other); }
    DisjointSet& operator=(DisjointSet other) { swap(other); return *this; }
    void swap(DisjointSet& other) noexcept {
        parent_.swap(other.parent_); sizes_.swap(other.sizes_); std::swap(components_, other.components_);
    }
    std::size_t size() const noexcept { return parent_.size(); }
    std::size_t components() const noexcept { return components_; }
    std::size_t find(std::size_t item) {
        check(item);
        while (parent_[item] != item) {
            parent_[item] = parent_[parent_[item]]; // Path halving.
            item = parent_[item];
        }
        return item;
    }
    bool unite(std::size_t a, std::size_t b) {
        check(a); check(b);
        a = find(a); b = find(b);
        if (a == b) return false;
        if (sizes_[a] < sizes_[b]) std::swap(a, b);
        parent_[b] = a;
        sizes_[a] += sizes_[b];
        --components_;
        return true;
    }
    bool connected(std::size_t a, std::size_t b) { check(a); check(b); return find(a) == find(b); }
    std::size_t component_size(std::size_t item) { return sizes_[find(item)]; }
};
}
