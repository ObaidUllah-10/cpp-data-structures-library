#pragma once
#include <cstddef>
#include <map>
#include <optional>
#include <string_view>
#include <utility>
#include <vector>
namespace cppds {
// Byte-oriented trie; empty strings are valid. Node indices survive vector growth.
class Trie {
    struct Node {
        std::map<unsigned char, std::size_t> children;
        bool terminal = false;
        std::size_t words = 0; // Live terminal nodes in this subtree.
    };
    std::vector<Node> nodes_{1};
    std::size_t size_ = 0;
    std::optional<std::size_t> locate(std::string_view text) const {
        std::size_t node = 0;
        for (unsigned char ch : text) {
            auto found = nodes_[node].children.find(ch);
            if (found == nodes_[node].children.end()) return std::nullopt;
            node = found->second;
        }
        return node;
    }
public:
    Trie() = default;
    Trie(const Trie&) = default;
    Trie& operator=(const Trie& other) {
        if (this != &other) { Trie temporary(other); swap(temporary); }
        return *this;
    }
    void swap(Trie& other) noexcept { nodes_.swap(other.nodes_); std::swap(size_, other.size_); }
    std::size_t size() const noexcept { return size_; }
    bool empty() const noexcept { return size_ == 0; }
    bool insert(std::string_view text) {
        std::size_t node = 0;
        std::vector<std::size_t> path{0};
        for (unsigned char ch : text) {
            auto found = nodes_[node].children.find(ch);
            if (found == nodes_[node].children.end()) {
                const auto next = nodes_.size();
                nodes_.emplace_back();
                try { nodes_[node].children.emplace(ch, next); }
                catch (...) { nodes_.pop_back(); throw; }
                node = next;
            } else node = found->second;
            path.push_back(node);
        }
        if (nodes_[node].terminal) return false;
        nodes_[node].terminal = true;
        for (auto index : path) ++nodes_[index].words;
        ++size_;
        return true;
    }
    bool contains(std::string_view text) const {
        const auto node = locate(text);
        return node && nodes_[*node].terminal;
    }
    bool starts_with(std::string_view prefix) const {
        const auto start = locate(prefix);
        return start && nodes_[*start].words > 0;
    }
    bool erase(std::string_view text) {
        const auto node = locate(text);
        if (!node || !nodes_[*node].terminal) return false;
        std::size_t current = 0;
        --nodes_[current].words;
        for (unsigned char ch : text) {
            current = nodes_[current].children.at(ch);
            --nodes_[current].words;
        }
        nodes_[*node].terminal = false;
        --size_;
        return true;
    }
    void clear() { Trie temporary; swap(temporary); }
};
}
