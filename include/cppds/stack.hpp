#pragma once
#include "dynamic_array.hpp"
#include <cstddef>
#include <utility>
namespace cppds {
template <class T>
class Stack {
    DynamicArray<T> items_;
public:
    bool empty() const noexcept { return items_.empty(); }
    std::size_t size() const noexcept { return items_.size(); }
    void push(T value) { items_.push_back(std::move(value)); }
    void pop() { items_.pop_back(); }
    T& top() { return items_.back(); }
    const T& top() const { return items_.back(); }
};
}
