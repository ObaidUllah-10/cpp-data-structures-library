#pragma once
#include <array>
#include <concepts>
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace cppds::modern {

// Fixed inline storage; constexpr operations also work at runtime.
// N > 0 is a compile-time contract, not a runtime error.
template <class T, std::size_t N>
requires (N > 0 && std::movable<T> && std::is_nothrow_move_constructible_v<T>)
class StaticRingBuffer {
    std::array<std::optional<T>, N> slots_{};
    std::size_t head_ = 0;
    std::size_t size_ = 0;

    constexpr std::size_t tail_index() const noexcept {
        // Avoid overflowing head + size, even for very large capacities.
        return size_ >= N - head_ ? size_ - (N - head_) : head_ + size_;
    }
public:
    constexpr std::size_t size() const noexcept { return size_; }
    static constexpr std::size_t capacity() noexcept { return N; }
    constexpr bool empty() const noexcept { return size_ == 0; }
    constexpr bool full() const noexcept { return size_ == N; }
    constexpr bool try_push(T value) noexcept {
        if (full()) return false;
        slots_[tail_index()].emplace(std::move(value));
        ++size_;
        return true;
    }
    constexpr std::optional<T> try_pop() noexcept {
        if (empty()) return std::nullopt;
        std::optional<T> result(std::move(*slots_[head_]));
        slots_[head_].reset();
        head_ = head_ == N - 1 ? 0 : head_ + 1;
        --size_;
        return result;
    }
    constexpr const T& front() const {
        if (empty()) throw std::out_of_range("StaticRingBuffer is empty");
        return *slots_[head_];
    }
};
} // namespace cppds::modern
