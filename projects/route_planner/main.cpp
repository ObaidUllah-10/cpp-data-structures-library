#include "route_planner.hpp"
#include <iostream>

int main(int argc, char** argv) {
    try {
        if (argc != 1 && argc != 3) throw std::invalid_argument("usage: route_planner [from to]");
        sample::routes::RoutePlanner planner({"Home", "Park", "Library", "Office", "Island"});
        planner.add_road("Home", "Library", 4);
        planner.add_road("Home", "Park", 1);
        planner.add_road("Park", "Library", 2);
        planner.add_road("Library", "Office", 3);
        planner.add_road("Park", "Office", 10);
        const std::string from = argc == 3 ? argv[1] : "Home", to = argc == 3 ? argv[2] : "Office";
        const auto route = planner.cheapest_route(from, to);
        if (!route) { std::cout << "No route from " << from << " to " << to << '\n'; return 0; }
        std::cout << "Cheapest route: ";
        for (std::size_t i = 0; i < route->stops.size(); ++i) {
            if (i != 0) std::cout << " -> ";
            std::cout << route->stops[i];
        }
        std::cout << "\nTotal cost: " << route->cost << '\n';
    } catch (const std::exception& error) { std::cerr << "Error: " << error.what() << '\n'; return 1; }
}
