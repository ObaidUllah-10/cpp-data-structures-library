#pragma once

#include <cstddef>
#include <initializer_list>
#include <memory>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace cppds {

// Raw storage separates allocated capacity from the number of live objects.
template <class T>
class DynamicArray {
    static_assert(std::is_copy_constructible<T>::value ||
                  std::is_nothrow_move_constructible<T>::value,
                  "T must be copyable or nothrow move constructible");
    using Alloc = std::allocator<T>;
    using Traits = std::allocator_traits<Alloc>;
    Alloc alloc_;
    T* data_ = nullptr;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;

public:
    DynamicArray() = default;
    DynamicArray(std::initializer_list<T> values) : DynamicArray() {
        // Build in a temporary: an exception during construction must free storage.
        DynamicArray temporary;
        temporary.reserve(values.size());
        for (const auto& value : values) temporary.push_back(value);
        swap(temporary);
    }
    DynamicArray(const DynamicArray& other) : DynamicArray() {
        DynamicArray temporary;
        temporary.reserve(other.size_);
        for (std::size_t i = 0; i < other.size_; ++i) temporary.push_back(other[i]);
        swap(temporary);
    }
    DynamicArray(DynamicArray&& other) noexcept { swap(other); }
    DynamicArray& operator=(DynamicArray other) noexcept {
        swap(other);
        return *this;
    }
    ~DynamicArray() {
        clear();
        if (data_) Traits::deallocate(alloc_, data_, capacity_);
    }
    void swap(DynamicArray& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }
    std::size_t size() const noexcept { return size_; }
    std::size_t capacity() const noexcept { return capacity_; }
    bool empty() const noexcept { return size_ == 0; }
    T& operator[](std::size_t index) noexcept { return data_[index]; }
    const T& operator[](std::size_t index) const noexcept { return data_[index]; }
    T& at(std::size_t index) {
        if (index >= size_) throw std::out_of_range("DynamicArray index");
        return data_[index];
    }
    const T& at(std::size_t index) const {
        if (index >= size_) throw std::out_of_range("DynamicArray index");
        return data_[index];
    }
    T& back() { return at(size_ == 0 ? 0 : size_ - 1); }
    const T& back() const { return at(size_ == 0 ? 0 : size_ - 1); }
    T* begin() noexcept { return data_; }
    const T* begin() const noexcept { return data_; }
    T* end() noexcept { return size_ == 0 ? data_ : data_ + size_; }
    const T* end() const noexcept { return size_ == 0 ? data_ : data_ + size_; }
    void reserve(std::size_t requested) {
        if (requested <= capacity_) return;
        if (requested > Traits::max_size(alloc_)) throw std::length_error("DynamicArray capacity");
        T* fresh = Traits::allocate(alloc_, requested);
        std::size_t built = 0;
        try {
            for (; built < size_; ++built)
                Traits::construct(alloc_, fresh + built, std::move_if_noexcept(data_[built]));
        } catch (...) {
            while (built) Traits::destroy(alloc_, fresh + --built);
            Traits::deallocate(alloc_, fresh, requested);
            throw;
        }
        const auto old_size = size_;
        clear();
        if (data_) Traits::deallocate(alloc_, data_, capacity_);
        data_ = fresh;
        size_ = old_size;
        capacity_ = requested;
    }
    // Passing by value protects push_back(array[0]) when growth reallocates.
    void push_back(T value) {
        if (size_ == capacity_) {
            const auto limit = Traits::max_size(alloc_);
            if (capacity_ == limit) throw std::length_error("DynamicArray full");
            reserve(capacity_ == 0 ? 1 : (capacity_ > limit / 2 ? limit : capacity_ * 2));
        }
        Traits::construct(alloc_, data_ + size_, std::move_if_noexcept(value));
        ++size_;
    }
    void pop_back() {
        if (empty()) throw std::out_of_range("DynamicArray is empty");
        Traits::destroy(alloc_, data_ + --size_);
    }
    void clear() noexcept {
        while (size_) Traits::destroy(alloc_, data_ + --size_);
    }
};
} // namespace cppds
