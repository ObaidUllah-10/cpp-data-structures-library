#pragma once
#include <cstddef>
#include <stdexcept>
#include <vector>
namespace cppds {
// Public indices are zero-based; prefix_sum(end) means [0,end).
template <class T = long long>
class FenwickTree {
    std::vector<T> tree_; // Zero-based Fenwick representation, no sentinel slot.
public:
    explicit FenwickTree(std::size_t size) : tree_(size, T{}) {}
    explicit FenwickTree(const std::vector<T>& values) : tree_(values) {
        for (std::size_t i = 0; i < tree_.size(); ++i) {
            const auto parent = i | (i + 1);
            if (parent < tree_.size()) tree_[parent] += tree_[i];
        }
    }
    std::size_t size() const noexcept { return tree_.size(); }
    void add(std::size_t index, const T& delta) {
        if (index >= size()) throw std::out_of_range("FenwickTree index");
        for (auto i = index; i < size();) {
            tree_[i] += delta;
            const auto next = i | (i + 1);
            if (next <= i) break; // Prevent unsigned wraparound at extreme sizes.
            i = next;
        }
    }
    T prefix_sum(std::size_t end) const {
        if (end > size()) throw std::out_of_range("FenwickTree prefix");
        T sum{};
        while (end > 0) { sum += tree_[end - 1]; end &= end - 1; }
        return sum;
    }
    T range_sum(std::size_t begin, std::size_t end) const {
        if (begin > end || end > size()) throw std::out_of_range("FenwickTree range");
        return prefix_sum(end) - prefix_sum(begin);
    }
};
}
