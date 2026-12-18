#include <cppds/fenwick_tree.hpp>
#include <cppds/segment_tree.hpp>
#include <cppds/sparse_table.hpp>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

int main() {
    const std::vector<long long> values{2, 4, 6, 8, 10};
    cppds::FenwickTree<long long> sums(values);
    std::cout << "sum [1,4): " << sums.range_sum(1, 4);
    sums.add(2, 3);
    std::cout << "; after adding 3 at index 2: " << sums.range_sum(1, 4) << '\n';
    const auto minimum = [](long long a, long long b) { return a < b ? a : b; };
    cppds::SegmentTree<long long, decltype(minimum)> dynamic_min(values, std::numeric_limits<long long>::max(), minimum);
    dynamic_min.set(2, -5);
    std::cout << "updated minimum [1,4): " << dynamic_min.query(1, 4) << '\n';
    cppds::SparseTable<long long> static_min(values);
    std::cout << "original minimum [1,4): " << static_min.query(1, 4) << '\n';
    cppds::SegmentTree<std::string> text(std::vector<std::string>{"data", " ", "structures"});
    std::cout << "ordered merge: " << text.query(0, 3) << '\n';
}
