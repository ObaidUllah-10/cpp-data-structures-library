#pragma once
#include "linked_list.hpp"
#include <cstddef>
#include <utility>
namespace cppds {
template <class T>
class Queue {
    LinkedList<T> items_;
public:
    bool empty() const noexcept { return items_.empty(); }
    std::size_t size() const noexcept { return items_.size(); }
    void push(T value) { items_.push_back(std::move(value)); }
    void pop() { items_.pop_front(); }
    T& front() { return items_.front(); }
    const T& front() const { return items_.front(); }
    T& back() { return items_.back(); }
    const T& back() const { return items_.back(); }
};
}
