#pragma once
#include <cppds/circular_queue.hpp>
#include <concepts>
#include <condition_variable>
#include <cstddef>
#include <mutex>
#include <optional>
#include <stdexcept>
#include <stop_token>
#include <type_traits>
#include <utility>

namespace cppds::modern {

// Bounded MPMC queue: a mutex protects the custom CircularQueue.
// Callers must close/cancel and join users BEFORE destroying this queue.
template <class T>
requires (std::movable<T> && std::is_nothrow_move_constructible_v<T>)
class BlockingQueue {
    CircularQueue<T> items_;
    mutable std::mutex mutex_;
    std::condition_variable_any readable_, writable_;
    bool closed_ = false;
public:
    explicit BlockingQueue(std::size_t capacity) : items_(capacity) {
        if (capacity == 0) throw std::invalid_argument("BlockingQueue capacity must be positive");
    }
    BlockingQueue(const BlockingQueue&) = delete;
    BlockingQueue& operator=(const BlockingQueue&) = delete;

    bool push(T value, std::stop_token stop = {}) {
        std::unique_lock lock(mutex_);
        const bool ready = writable_.wait(lock, stop, [&] { return closed_ || !items_.full(); });
        if (!ready || stop.stop_requested() || closed_) return false;
        items_.push(std::move(value));
        lock.unlock();
        readable_.notify_one();
        return true;
    }
    std::optional<T> pop(std::stop_token stop = {}) {
        std::unique_lock lock(mutex_);
        const bool ready = readable_.wait(lock, stop, [&] { return closed_ || !items_.empty(); });
        if (!ready || stop.stop_requested() || items_.empty()) return std::nullopt;
        std::optional<T> value(std::move(items_.front()));
        items_.pop();
        lock.unlock();
        writable_.notify_one();
        return value;
    }
    void close() {
        { std::lock_guard lock(mutex_); closed_ = true; }
        readable_.notify_all();
        writable_.notify_all();
    }
    bool closed() const { std::lock_guard lock(mutex_); return closed_; }
    std::size_t size() const { std::lock_guard lock(mutex_); return items_.size(); }
};
} // namespace cppds::modern
