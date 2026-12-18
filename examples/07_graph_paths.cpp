#include <cppds/graph.hpp>
#include <iostream>

int main() {
    cppds::Graph roads(6);
    roads.add_edge(0, 1, 4); roads.add_edge(0, 2, 1);
    roads.add_edge(2, 1, 2); roads.add_edge(1, 3, 1); roads.add_edge(3, 4, 3);
    std::cout << "BFS:";
    for (auto vertex : roads.bfs(0)) std::cout << ' ' << vertex;
    std::cout << "\nDFS:";
    for (auto vertex : roads.dfs(0)) std::cout << ' ' << vertex;
    std::cout << "\nfewest-edge path to 4:";
    const auto path = roads.shortest_path(0, 4);
    if (path) for (auto vertex : *path) std::cout << ' ' << vertex;
    const auto costs = roads.dijkstra(0);
    std::cout << "\nweighted cost to 4: " << *costs[4]
              << "; vertex 5 reachable: " << std::boolalpha << costs[5].has_value() << '\n';
}
