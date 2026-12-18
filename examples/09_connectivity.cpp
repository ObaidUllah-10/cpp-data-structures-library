#include <cppds/disjoint_set.hpp>
#include <algorithm>
#include <iostream>
#include <tuple>
#include <vector>

int main() {
    // Kruskal: take cheapest edges that join previously disconnected components.
    using Edge = std::tuple<int, std::size_t, std::size_t>; // cost, from, to
    std::vector<Edge> edges{{4, 0, 1}, {1, 0, 2}, {2, 1, 2}, {3, 1, 3}, {5, 2, 3}};
    std::sort(edges.begin(), edges.end());
    cppds::DisjointSet components(4);
    int total = 0;
    for (const auto& [cost, from, to] : edges) if (components.unite(from, to)) {
        total += cost;
        std::cout << from << " -- " << to << " costs " << cost << '\n';
    }
    std::cout << "minimum spanning tree cost: " << total << "; components: " << components.components() << '\n';
    // For disconnected input this algorithm produces a minimum spanning FOREST.
}
