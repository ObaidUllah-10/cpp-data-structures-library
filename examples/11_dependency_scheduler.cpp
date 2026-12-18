#include <cppds/graph.hpp>
#include <iostream>
#include <string>
#include <vector>

int main() {
    const std::vector<std::string> tasks{"configure", "compile", "test", "package"};
    cppds::Graph dependencies(tasks.size(), true);
    dependencies.add_edge(0, 1); dependencies.add_edge(1, 2); dependencies.add_edge(2, 3);
    const auto order = dependencies.topological_sort();
    if (!order) { std::cerr << "Dependency cycle detected\n"; return 1; }
    for (auto task : *order) std::cout << tasks[task] << '\n';
    dependencies.add_edge(3, 1);
    std::cout << "cycle detected after adding package -> compile: "
              << std::boolalpha << !dependencies.topological_sort().has_value() << '\n';
}
