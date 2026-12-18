#pragma once
#include <algorithm>
#include <cstddef>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>
namespace cppds {
class Graph {
public:
    using Weight = long long;
    struct Edge { std::size_t to; Weight weight; };
    using Distances = std::vector<std::optional<Weight>>;
private:
    std::vector<std::vector<Edge>> adjacency_;
    bool directed_;
    void check(std::size_t vertex) const {
        if (vertex >= size()) throw std::out_of_range("Graph vertex");
    }
public:
    explicit Graph(std::size_t vertices, bool directed = false)
        : adjacency_(vertices), directed_(directed) {}
    std::size_t size() const noexcept { return adjacency_.size(); }
    bool directed() const noexcept { return directed_; }
    void add_edge(std::size_t from, std::size_t to, Weight weight = 1) {
        check(from); check(to);
        adjacency_[from].push_back({to, weight});
        if (!directed_ && from != to) {
            try { adjacency_[to].push_back({from, weight}); }
            catch (...) { adjacency_[from].pop_back(); throw; }
        }
    }
    const std::vector<Edge>& neighbors(std::size_t vertex) const { check(vertex); return adjacency_[vertex]; }
    std::vector<std::size_t> bfs(std::size_t start) const {
        check(start);
        std::vector<bool> visited(size(), false);
        std::queue<std::size_t> pending;
        std::vector<std::size_t> order;
        pending.push(start); visited[start] = true;
        while (!pending.empty()) {
            const auto current = pending.front(); pending.pop();
            order.push_back(current);
            for (const auto& edge : adjacency_[current]) if (!visited[edge.to]) {
                visited[edge.to] = true; pending.push(edge.to);
            }
        }
        return order;
    }
    std::vector<std::size_t> dfs(std::size_t start) const {
        check(start);
        std::vector<bool> visited(size(), false);
        std::vector<std::size_t> pending{start}, order;
        while (!pending.empty()) {
            const auto current = pending.back(); pending.pop_back();
            if (visited[current]) continue;
            visited[current] = true; order.push_back(current);
            for (auto it = adjacency_[current].rbegin(); it != adjacency_[current].rend(); ++it)
                if (!visited[it->to]) pending.push_back(it->to);
        }
        return order;
    }
    std::optional<std::vector<std::size_t>> shortest_path(std::size_t start, std::size_t target) const {
        check(start); check(target);
        std::vector<std::size_t> parent(size(), size());
        std::queue<std::size_t> pending;
        parent[start] = start; pending.push(start);
        while (!pending.empty() && parent[target] == size()) {
            const auto current = pending.front(); pending.pop();
            for (const auto& edge : adjacency_[current]) if (parent[edge.to] == size()) {
                parent[edge.to] = current; pending.push(edge.to);
            }
        }
        if (parent[target] == size()) return std::nullopt;
        std::vector<std::size_t> path;
        for (auto at = target;; at = parent[at]) {
            path.push_back(at);
            if (at == start) break;
        }
        std::reverse(path.begin(), path.end());
        return path; // Minimum EDGE COUNT; weights are intentionally ignored.
    }
    Distances dijkstra(std::size_t start) const {
        check(start);
        for (const auto& neighbors : adjacency_)
            for (const auto& edge : neighbors)
                if (edge.weight < 0) throw std::invalid_argument("Dijkstra requires nonnegative weights");
        Distances distance(size());
        using Item = std::pair<Weight, std::size_t>;
        std::priority_queue<Item, std::vector<Item>, std::greater<Item>> pending;
        distance[start] = 0; pending.push({0, start});
        while (!pending.empty()) {
            const auto [cost, current] = pending.top(); pending.pop();
            if (cost != *distance[current]) continue;
            for (const auto& edge : adjacency_[current]) {
                if (cost > std::numeric_limits<Weight>::max() - edge.weight)
                    throw std::overflow_error("Dijkstra distance overflow");
                const auto candidate = cost + edge.weight;
                if (!distance[edge.to] || candidate < *distance[edge.to]) {
                    distance[edge.to] = candidate;
                    pending.push({candidate, edge.to});
                }
            }
        }
        return distance;
    }
    std::optional<std::vector<std::size_t>> topological_sort() const {
        if (!directed_) throw std::invalid_argument("Topological sort requires a directed graph");
        std::vector<std::size_t> indegree(size(), 0), order;
        for (const auto& neighbors : adjacency_) for (const auto& edge : neighbors) ++indegree[edge.to];
        std::queue<std::size_t> ready;
        for (std::size_t i = 0; i < size(); ++i) if (indegree[i] == 0) ready.push(i);
        while (!ready.empty()) {
            const auto current = ready.front(); ready.pop(); order.push_back(current);
            for (const auto& edge : adjacency_[current]) if (--indegree[edge.to] == 0) ready.push(edge.to);
        }
        if (order.size() != size()) return std::nullopt;
        return order;
    }
};
}
