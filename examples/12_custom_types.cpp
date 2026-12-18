#include <cppds/binary_heap.hpp>
#include <cppds/hash_map.hpp>
#include <iostream>
#include <string>

struct Job { int priority; std::string name; };
struct HigherPriority {
    bool operator()(const Job& a, const Job& b) const noexcept { return a.priority > b.priority; }
};
struct Point {
    int x, y;
    bool operator==(const Point& other) const noexcept { return x == other.x && y == other.y; }
};
struct PointHash {
    std::size_t operator()(const Point& point) const noexcept {
        const auto first = std::hash<int>{}(point.x), second = std::hash<int>{}(point.y);
        return first ^ (second + std::size_t{0x9e3779b9U} + (first << 6U) + (first >> 2U));
    }
};
int main() {
    cppds::BinaryHeap<Job, HigherPriority> jobs;
    jobs.push({1, "background sync"}); jobs.push({5, "save document"});
    std::cout << "next job: " << jobs.top().name << '\n';
    cppds::HashMap<Point, std::string, PointHash> labels;
    labels.insert_or_assign({2, 3}, "library");
    std::cout << "point (2,3): " << labels.at({2, 3}) << '\n';
}
