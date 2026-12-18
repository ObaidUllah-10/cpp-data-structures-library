#pragma once
#include <cppds/binary_heap.hpp>
#include <cppds/graph.hpp>
#include <cppds/hash_map.hpp>
#include <algorithm>
#include <cstddef>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace sample::routes {
struct Route { long long cost; std::vector<std::string> stops; };

class RoutePlanner {
    std::vector<std::string> names_;
    cppds::HashMap<std::string, std::size_t> ids_;
    cppds::Graph graph_;
public:
    explicit RoutePlanner(std::vector<std::string> names)
        : names_(std::move(names)), graph_(names_.size()) {
        for (std::size_t i = 0; i < names_.size(); ++i) {
            if (names_[i].empty() || ids_.contains(names_[i]))
                throw std::invalid_argument("place names must be nonempty and unique");
            ids_.insert_or_assign(names_[i], i);
        }
    }
    void add_road(const std::string& from, const std::string& to, long long cost) {
        if (cost < 0) throw std::invalid_argument("road cost must be nonnegative");
        graph_.add_edge(ids_.at(from), ids_.at(to), cost);
    }
    std::optional<Route> cheapest_route(const std::string& from, const std::string& to) const {
        const auto start = ids_.at(from), target = ids_.at(to);
        std::vector<std::optional<long long>> distance(names_.size());
        std::vector<std::size_t> parent(names_.size(), names_.size());
        cppds::BinaryHeap<std::pair<long long, std::size_t>> pending;
        distance[start] = 0;
        parent[start] = start;
        pending.push({0, start});
        while (!pending.empty()) {
            const auto [cost, current] = pending.top(); pending.pop();
            if (cost != *distance[current]) continue;
            if (current == target) break;
            for (const auto& edge : graph_.neighbors(current)) {
                if (cost > std::numeric_limits<long long>::max() - edge.weight)
                    throw std::overflow_error("route cost overflow");
                const auto candidate = cost + edge.weight;
                if (!distance[edge.to] || candidate < *distance[edge.to]) {
                    distance[edge.to] = candidate;
                    parent[edge.to] = current;
                    pending.push({candidate, edge.to});
                }
            }
        }
        if (!distance[target]) return std::nullopt;
        Route route{*distance[target], {}};
        for (auto current = target;; current = parent[current]) {
            route.stops.push_back(names_[current]);
            if (current == start) break;
        }
        std::reverse(route.stops.begin(), route.stops.end());
        return route;
    }
};
} // namespace sample::routes
