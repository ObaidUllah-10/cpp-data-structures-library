#pragma once
#include <concepts>
#include <coroutine>
#include <cstddef>
#include <exception>
#include <iterator>
#include <optional>
#include <stdexcept>
#include <utility>

namespace cppds::modern {

// Synchronous, single-pass owning coroutine range. This is not std::generator (C++23).
template <std::movable T>
class Generator {
public:
    struct promise_type;
    using Handle = std::coroutine_handle<promise_type>;
    struct promise_type {
        std::optional<T> current;
        std::exception_ptr failure;
        Generator get_return_object() { return Generator(Handle::from_promise(*this)); }
        std::suspend_always initial_suspend() const noexcept { return {}; }
        std::suspend_always final_suspend() const noexcept { return {}; }
        std::suspend_always yield_value(T value) {
            current.emplace(std::move(value));
            return {};
        }
        void return_void() const noexcept {}
        void unhandled_exception() noexcept { failure = std::current_exception(); }
    };

private:
    Handle handle_{};
    bool started_ = false;
    explicit Generator(Handle handle) noexcept : handle_(handle) {}
    static void advance(Handle handle) {
        if (!handle || handle.done()) throw std::out_of_range("Generator is exhausted");
        handle.resume();
        if (handle.promise().failure) std::rethrow_exception(handle.promise().failure);
    }
public:
    class iterator {
        Handle handle_{}; // Observer; the Generator owns the frame.
    public:
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using iterator_concept = std::input_iterator_tag;
        using iterator_category = std::input_iterator_tag;
        iterator() = default;
        explicit iterator(Handle handle) noexcept : handle_(handle) {}
        const T& operator*() const {
            if (!handle_ || handle_.done()) throw std::out_of_range("Generator iterator is exhausted");
            return *handle_.promise().current;
        }
        iterator& operator++() { advance(handle_); return *this; }
        void operator++(int) { ++*this; }
        bool operator==(std::default_sentinel_t) const noexcept { return !handle_ || handle_.done(); }
    };

    Generator() = default;
    Generator(const Generator&) = delete;
    Generator& operator=(const Generator&) = delete;
    Generator(Generator&& other) noexcept
        : handle_(std::exchange(other.handle_, {})), started_(std::exchange(other.started_, false)) {}
    Generator& operator=(Generator&& other) noexcept {
        if (this != &other) {
            if (handle_) handle_.destroy();
            handle_ = std::exchange(other.handle_, {});
            started_ = std::exchange(other.started_, false);
        }
        return *this;
    }
    ~Generator() { if (handle_) handle_.destroy(); }
    iterator begin() {
        if (handle_ && !started_) {
            started_ = true;
            advance(handle_);
        }
        return iterator(handle_);
    }
    std::default_sentinel_t end() const noexcept { return {}; }
};
} // namespace cppds::modern
