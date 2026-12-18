#include <cppds/cpp20/generator.hpp>
#include <cppds/graph.hpp>
#include <cstddef>
#include <iostream>
#include <queue>
#include <ranges>
#include <stdexcept>
#include <utility>
#include <vector>

// Own a graph snapshot in the coroutine frame: no dangling reference after suspension.
cppds::modern::Generator<std::size_t> bfs_vertices(cppds::Graph graph, std::size_t start) {
    if (start >= graph.size()) throw std::out_of_range("BFS start vertex");
    std::vector<bool> seen(graph.size(), false);
    std::queue<std::size_t> pending;
    seen[start] = true; pending.push(start);
    while (!pending.empty()) {
        const auto current = pending.front(); pending.pop();
        co_yield current; // Resume on the next iterator increment.
        for (const auto& edge : graph.neighbors(current)) if (!seen[edge.to]) {
            seen[edge.to] = true; pending.push(edge.to);
        }
    }
}
static_assert(std::ranges::input_range<cppds::modern::Generator<std::size_t>>);

int main() {
    cppds::Graph graph(5);
    graph.add_edge(0, 1); graph.add_edge(0, 2); graph.add_edge(1, 3); graph.add_edge(2, 4);
    auto visits = bfs_vertices(std::move(graph), 0);
    std::cout << "Lazy BFS:";
    for (auto vertex : visits) std::cout << ' ' << vertex;
    std::cout << "\nConsumed once: " << std::boolalpha << (visits.begin() == visits.end()) << '\n';
}
