#include <cppds/hash_map.hpp>
#include <algorithm>
#include <chrono>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <stdexcept>
#include <unordered_set>
#include <vector>

namespace {
volatile std::size_t sink = 0;
template <class Lookup>
void measure(const char* name, const std::vector<int>& queries, std::size_t expected, Lookup lookup) {
    std::vector<double> samples;
    for (int trial = 0; trial < 6; ++trial) {
        const auto start = std::chrono::steady_clock::now();
        std::size_t hits = 0;
        for (int key : queries) hits += lookup(key) ? 1U : 0U;
        const auto stop = std::chrono::steady_clock::now();
        if (hits != expected) throw std::runtime_error("lookup result mismatch");
        sink += hits;
        if (trial != 0) samples.push_back(std::chrono::duration<double, std::micro>(stop - start).count());
    }
    std::sort(samples.begin(), samples.end());
    std::cout << std::left << std::setw(24) << name << std::right << std::fixed
              << std::setprecision(2) << samples[samples.size() / 2] << " us (median of 5)\n";
}
}

int main() {
    constexpr int count = 4000;
    constexpr std::size_t query_count = 12000;
    std::vector<int> values(count);
    std::iota(values.begin(), values.end(), 0);
    std::unordered_set<int> standard(values.begin(), values.end());
    cppds::HashMap<int, bool> custom;
    for (int value : values) custom.insert_or_assign(value, true);
    std::mt19937 random(42);
    std::vector<int> queries(query_count);
    std::size_t expected = 0;
    for (auto& key : queries) { key = static_cast<int>(random() % (count * 2)); expected += key < count ? 1U : 0U; }
    std::cout << "Lookup only; n=" << count << ", queries=" << query_count
              << ", hits=" << expected << ", seed=42\n";
    measure("vector linear scan", queries, expected, [&](int key) {
        return std::find(values.begin(), values.end(), key) != values.end();
    });
    measure("sorted vector search", queries, expected, [&](int key) {
        return std::binary_search(values.begin(), values.end(), key);
    });
    measure("std::unordered_set", queries, expected, [&](int key) { return standard.find(key) != standard.end(); });
    measure("cppds::HashMap", queries, expected, [&](int key) { return custom.contains(key); });
    std::cout << "Checksum: " << sink << "\nTimings depend on compiler, hardware, and workload.\n";
}
