#pragma once
#include <algorithm>
#include <cstddef>
#include <functional>
#include <memory>
#include <utility>
#include <vector>
namespace cppds {
template <class T, class Compare = std::less<T>>
class AVLTree {
    struct Node {
        T value;
        int height = 1;
        std::unique_ptr<Node> left, right;
        explicit Node(T item) : value(std::move(item)) {}
    };
    using Link = std::unique_ptr<Node>;
    Link root_;
    std::size_t size_ = 0;
    Compare before_;
    static int height_of(const Link& node) { return node ? node->height : 0; }
    static void update(Node& node) {
        node.height = 1 + std::max(height_of(node.left), height_of(node.right));
    }
    static int balance(const Link& node) { return height_of(node->left) - height_of(node->right); }
    static void rotate_left(Link& node) {
        auto pivot = std::move(node->right);
        node->right = std::move(pivot->left);
        update(*node);
        pivot->left = std::move(node);
        update(*pivot);
        node = std::move(pivot);
    }
    static void rotate_right(Link& node) {
        auto pivot = std::move(node->left);
        node->left = std::move(pivot->right);
        update(*node);
        pivot->right = std::move(node);
        update(*pivot);
        node = std::move(pivot);
    }
    static void rebalance(Link& node) {
        if (!node) return;
        update(*node);
        if (balance(node) > 1) {
            if (balance(node->left) < 0) rotate_left(node->left);
            rotate_right(node);
        } else if (balance(node) < -1) {
            if (balance(node->right) > 0) rotate_right(node->right);
            rotate_left(node);
        }
    }
    bool insert_at(Link& node, T& value) {
        if (!node) { node = std::make_unique<Node>(std::move(value)); return true; }
        bool inserted;
        if (before_(value, node->value)) inserted = insert_at(node->left, value);
        else if (before_(node->value, value)) inserted = insert_at(node->right, value);
        else return false;
        rebalance(node);
        return inserted;
    }
    static Link extract_min(Link& node) {
        if (!node->left) {
            auto result = std::move(node);
            node = std::move(result->right);
            return result;
        }
        auto result = extract_min(node->left);
        rebalance(node);
        return result;
    }
    bool erase_at(Link& node, const T& value) {
        if (!node) return false;
        bool erased;
        if (before_(value, node->value)) erased = erase_at(node->left, value);
        else if (before_(node->value, value)) erased = erase_at(node->right, value);
        else {
            auto old = std::move(node);
            if (!old->left) node = std::move(old->right);
            else if (!old->right) node = std::move(old->left);
            else {
                node = extract_min(old->right);
                node->left = std::move(old->left);
                node->right = std::move(old->right);
            }
            erased = true;
        }
        rebalance(node);
        return erased;
    }
    static void traverse(const Link& node, std::vector<T>& result) {
        if (!node) return;
        traverse(node->left, result);
        result.push_back(node->value);
        traverse(node->right, result);
    }
    // Checks cached heights and every balance factor; ordering is checked by tests.
    static int checked_height(const Link& node) {
        if (!node) return 0;
        const int left = checked_height(node->left), right = checked_height(node->right);
        if (left < 0 || right < 0 || left - right > 1 || right - left > 1 ||
            node->height != 1 + std::max(left, right)) return -1;
        return node->height;
    }
public:
    explicit AVLTree(Compare compare = Compare{}) : before_(std::move(compare)) {}
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;
    AVLTree(AVLTree&&) = delete;
    AVLTree& operator=(AVLTree&&) = delete;
    bool empty() const noexcept { return size_ == 0; }
    std::size_t size() const noexcept { return size_; }
    int height() const noexcept { return height_of(root_); }
    bool is_balanced() const { return checked_height(root_) >= 0; }
    bool insert(T value) {
        if (!insert_at(root_, value)) return false;
        ++size_;
        return true;
    }
    bool erase(const T& value) {
        if (!erase_at(root_, value)) return false;
        --size_;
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
    std::vector<T> inorder() const {
        std::vector<T> result;
        result.reserve(size_);
        traverse(root_, result);
        return result;
    }
    void clear() noexcept { root_.reset(); size_ = 0; }
};
}
