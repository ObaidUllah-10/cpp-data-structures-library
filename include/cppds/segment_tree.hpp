#pragma once
#include <cstddef>
#include <functional>
#include <stdexcept>
#include <utility>
#include <vector>
namespace cppds {
// Merge must be associative; identity must be neutral on both sides.
// Commutativity is NOT required: query preserves left-to-right order.
template <class T, class Merge = std::plus<T>>
class SegmentTree {
    std::size_t size_;
    T identity_;
    Merge merge_;
    std::vector<T> tree_;
public:
    explicit SegmentTree(const std::vector<T>& values, T identity = T{}, Merge merge = Merge{})
        : size_(values.size()), identity_(std::move(identity)), merge_(std::move(merge)) {
        if (size_ > tree_.max_size() / 2) throw std::length_error("SegmentTree size");
        tree_.assign(size_ * 2, identity_);
        for (std::size_t i = 0; i < size_; ++i) tree_[size_ + i] = values[i];
        for (auto i = size_; i > 1; --i) {
            const auto parent = i - 1;
            tree_[parent] = merge_(tree_[parent * 2], tree_[parent * 2 + 1]);
        }
    }
    SegmentTree(const SegmentTree&) = default;
    SegmentTree& operator=(const SegmentTree&) = default;
    // Copy-only, keeping size and storage consistent even when passed an rvalue.
    std::size_t size() const noexcept { return size_; }
    void set(std::size_t index, T value) {
        if (index >= size_) throw std::out_of_range("SegmentTree index");
        auto node = index + size_;
        tree_[node] = std::move(value);
        while (node > 1) {
            node /= 2;
            tree_[node] = merge_(tree_[node * 2], tree_[node * 2 + 1]);
        }
    }
    T query(std::size_t begin, std::size_t end) const {
        if (begin > end || end > size_) throw std::out_of_range("SegmentTree range");
        T left = identity_, right = identity_;
        begin += size_; end += size_;
        while (begin < end) {
            if (begin & 1U) left = merge_(left, tree_[begin++]);
            if (end & 1U) right = merge_(tree_[--end], right);
            begin /= 2; end /= 2;
        }
        return merge_(left, right);
    }
};
}
