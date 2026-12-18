#pragma once
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>
namespace cppds {
template <class T>
class CircularQueue {
    std::vector<std::optional<T>> slots_;
    std::size_t head_ = 0;
    std::size_t size_ = 0;
public:
    explicit CircularQueue(std::size_t capacity) : slots_(capacity) {}
    CircularQueue(const CircularQueue&) = default;
    CircularQueue(CircularQueue&& other) noexcept { swap(other); }
    CircularQueue& operator=(CircularQueue other) { swap(other); return *this; }
    void swap(CircularQueue& other) noexcept {
        slots_.swap(other.slots_);
        std::swap(head_, other.head_);
        std::swap(size_, other.size_);
    }
    std::size_t capacity() const noexcept { return slots_.size(); }
    std::size_t size() const noexcept { return size_; }
    bool empty() const noexcept { return size_ == 0; }
    bool full() const noexcept { return size_ == capacity(); }
    bool push(T value) {
        if (full()) return false;
        slots_[(head_ + size_) % capacity()].emplace(std::move(value));
        ++size_;
        return true;
    }
    T& front() {
        if (empty()) throw std::out_of_range("CircularQueue is empty");
        return *slots_[head_];
    }
    const T& front() const {
        if (empty()) throw std::out_of_range("CircularQueue is empty");
        return *slots_[head_];
    }
    void pop() {
        if (empty()) throw std::out_of_range("CircularQueue is empty");
        slots_[head_].reset();
        head_ = (head_ + 1) % capacity();
        --size_;
    }
};
}
