#pragma once

#include <cstddef>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cppds {
template <class T>
class LinkedList {
    struct Node {
        T value;
        std::unique_ptr<Node> next;
        explicit Node(T item) : value(std::move(item)) {}
    };
    std::unique_ptr<Node> head_;
    Node* tail_ = nullptr; // Observer: ownership always belongs to head_/next.
    std::size_t size_ = 0;
public:
    LinkedList() = default;
    LinkedList(const LinkedList& other) {
        LinkedList temporary;
        for (auto* p = other.head_.get(); p; p = p->next.get()) temporary.push_back(p->value);
        swap(temporary);
    }
    LinkedList(LinkedList&& other) noexcept { swap(other); }
    LinkedList& operator=(LinkedList other) noexcept { swap(other); return *this; }
    ~LinkedList() { clear(); }
    void swap(LinkedList& other) noexcept {
        head_.swap(other.head_);
        std::swap(tail_, other.tail_);
        std::swap(size_, other.size_);
    }
    std::size_t size() const noexcept { return size_; }
    bool empty() const noexcept { return size_ == 0; }
    T& front() {
        if (empty()) throw std::out_of_range("LinkedList is empty");
        return head_->value;
    }
    const T& front() const {
        if (empty()) throw std::out_of_range("LinkedList is empty");
        return head_->value;
    }
    T& back() {
        if (empty()) throw std::out_of_range("LinkedList is empty");
        return tail_->value;
    }
    const T& back() const {
        if (empty()) throw std::out_of_range("LinkedList is empty");
        return tail_->value;
    }
    void push_front(T value) {
        auto node = std::make_unique<Node>(std::move(value));
        if (empty()) tail_ = node.get();
        node->next = std::move(head_);
        head_ = std::move(node);
        ++size_;
    }
    void push_back(T value) {
        auto node = std::make_unique<Node>(std::move(value));
        auto* raw = node.get();
        if (tail_) tail_->next = std::move(node);
        else head_ = std::move(node);
        tail_ = raw;
        ++size_;
    }
    void pop_front() {
        if (empty()) throw std::out_of_range("LinkedList is empty");
        auto old = std::move(head_);
        head_ = std::move(old->next);
        if (--size_ == 0) tail_ = nullptr;
    }
    bool erase_first(const T& value) {
        auto* link = &head_;
        Node* previous = nullptr;
        while (*link) {
            if ((*link)->value == value) {
                auto old = std::move(*link);
                *link = std::move(old->next);
                if (old.get() == tail_) tail_ = previous;
                --size_;
                return true;
            }
            previous = link->get();
            link = &(*link)->next;
        }
        return false;
    }
    bool contains(const T& value) const {
        for (auto* p = head_.get(); p; p = p->next.get()) if (p->value == value) return true;
        return false;
    }
    void reverse() noexcept {
        tail_ = head_.get();
        std::unique_ptr<Node> previous;
        while (head_) {
            auto next = std::move(head_->next);
            head_->next = std::move(previous);
            previous = std::move(head_);
            head_ = std::move(next);
        }
        head_ = std::move(previous);
    }
    std::vector<T> to_vector() const {
        std::vector<T> result;
        result.reserve(size_);
        for (auto* p = head_.get(); p; p = p->next.get()) result.push_back(p->value);
        return result;
    }
    void clear() noexcept {
        // Iterative destruction avoids recursion proportional to list length.
        while (head_) {
            auto old = std::move(head_);
            head_ = std::move(old->next);
        }
        tail_ = nullptr;
        size_ = 0;
    }
};
} // namespace cppds
