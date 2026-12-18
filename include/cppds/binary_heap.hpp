#pragma once
#include <cstddef>
#include <functional>
#include <stdexcept>
#include <utility>
#include <vector>
namespace cppds {
// Compare(a,b) means a has HIGHER priority: std::less<T> gives a min-heap.
template <class T, class Compare = std::less<T>>
class BinaryHeap {
    std::vector<T> items_;
    Compare before_;
    void sift_down(std::size_t index) {
        while (index < items_.size() / 2) {
            auto child = index * 2 + 1;
            if (child + 1 < items_.size() && before_(items_[child + 1], items_[child])) ++child;
            if (!before_(items_[child], items_[index])) break;
            std::swap(items_[child], items_[index]);
            index = child;
        }
    }
public:
    explicit BinaryHeap(Compare compare = Compare{}) : before_(std::move(compare)) {}
    explicit BinaryHeap(std::vector<T> values, Compare compare = Compare{})
        : items_(std::move(values)), before_(std::move(compare)) {
        for (auto i = items_.size() / 2; i > 0; --i) sift_down(i - 1);
    }
    bool empty() const noexcept { return items_.empty(); }
    std::size_t size() const noexcept { return items_.size(); }
    const T& top() const {
        if (empty()) throw std::out_of_range("BinaryHeap is empty");
        return items_.front();
    }
    void push(T value) {
        items_.push_back(std::move(value));
        auto index = items_.size() - 1;
        while (index > 0) {
            auto parent = (index - 1) / 2;
            if (!before_(items_[index], items_[parent])) break;
            std::swap(items_[index], items_[parent]);
            index = parent;
        }
    }
    void pop() {
        if (empty()) throw std::out_of_range("BinaryHeap is empty");
        if (items_.size() == 1) { items_.pop_back(); return; }
        std::swap(items_.front(), items_.back());
        items_.pop_back();
        sift_down(0);
    }
};
}
