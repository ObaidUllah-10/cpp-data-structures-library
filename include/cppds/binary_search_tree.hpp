#pragma once
#include <cstddef>
#include <functional>
#include <memory>
#include <utility>
#include <vector>
namespace cppds {
// Unique-key, unbalanced tree. Sorted insertion deliberately demonstrates O(n) height.
template <class T, class Compare = std::less<T>>
class BinarySearchTree {
    struct Node {
        T value;
        std::unique_ptr<Node> left, right;
        explicit Node(T item) : value(std::move(item)) {}
    };
    std::unique_ptr<Node> root_;
    std::size_t size_ = 0;
    Compare before_;
public:
    explicit BinarySearchTree(Compare compare = Compare{}) : before_(std::move(compare)) {}
    BinarySearchTree(const BinarySearchTree&) = delete;
    BinarySearchTree& operator=(const BinarySearchTree&) = delete;
    BinarySearchTree(BinarySearchTree&& other) = delete;
    BinarySearchTree& operator=(BinarySearchTree&& other) = delete;
    ~BinarySearchTree() { clear(); }
    bool empty() const noexcept { return size_ == 0; }
    std::size_t size() const noexcept { return size_; }
    bool insert(T value) {
        auto* link = &root_;
        while (*link) {
            if (before_(value, (*link)->value)) link = &(*link)->left;
            else if (before_((*link)->value, value)) link = &(*link)->right;
            else return false;
        }
        *link = std::make_unique<Node>(std::move(value));
        ++size_;
        return true;
    }
    bool contains(const T& value) const {
        auto* node = root_.get();
        while (node) {
            if (before_(value, node->value)) node = node->left.get();
            else if (before_(node->value, value)) node = node->right.get();
            else return true;
        }
        return false;
    }
    bool erase(const T& value) {
        auto* link = &root_;
        while (*link) {
            if (before_(value, (*link)->value)) link = &(*link)->left;
            else if (before_((*link)->value, value)) link = &(*link)->right;
            else break;
        }
        if (!*link) return false;
        auto removed = std::move(*link);
        if (!removed->left) *link = std::move(removed->right);
        else if (!removed->right) *link = std::move(removed->left);
        else {
            // Transplant the successor node rather than assigning a stored key.
            auto* successor_link = &removed->right;
            while ((*successor_link)->left) successor_link = &(*successor_link)->left;
            auto successor = std::move(*successor_link);
            *successor_link = std::move(successor->right);
            successor->left = std::move(removed->left);
            successor->right = std::move(removed->right);
            *link = std::move(successor);
        }
        --size_;
        return true;
    }
    std::vector<T> inorder() const {
        std::vector<T> result;
        std::vector<const Node*> pending;
        auto* current = root_.get();
        while (current || !pending.empty()) {
            while (current) { pending.push_back(current); current = current->left.get(); }
            const auto* node = pending.back();
            pending.pop_back();
            result.push_back(node->value);
            current = node->right.get();
        }
        return result;
    }
    void clear() noexcept {
        // Rotate away left links, then destroy one childless node at a time.
        while (root_) {
            if (root_->left) {
                auto left = std::move(root_->left);
                root_->left = std::move(left->right);
                left->right = std::move(root_);
                root_ = std::move(left);
            } else {
                auto old = std::move(root_);
                root_ = std::move(old->right);
            }
        }
        size_ = 0;
    }
};
}
