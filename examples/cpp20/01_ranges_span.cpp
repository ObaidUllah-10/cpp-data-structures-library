#include <cppds/cpp20/range_algorithms.hpp>
#include <algorithm>
#include <iostream>
#include <ranges>
#include <span>
#include <string>
#include <vector>

struct Product { std::string name; int stock; };

int main() {
    std::vector<Product> products{{"pens", 12}, {"books", 0}, {"bags", 4}, {"paper", 20}};
    // The view borrows products; no intermediate vector is allocated by the pipeline.
    auto available = products | std::views::filter([](const Product& item) { return item.stock > 0; })
                              | std::views::transform([](const Product& item) { return item.name; });
    auto names = cppds::modern::collect(available);
    std::ranges::sort(names);
    std::cout << "In stock:";
    for (const auto& name : names) std::cout << ' ' << name;

    const std::vector<int> delivery_minutes{18, 7, 12, 4, 9};
    const auto fastest = cppds::modern::smallest_k<int>(std::span<const int>(delivery_minutes), 3);
    std::cout << "\nFastest three:";
    for (int minutes : fastest) std::cout << ' ' << minutes;
    std::ranges::sort(products, {}, &Product::stock); // A projection avoids a custom comparator.
    std::cout << "\nLowest stock: " << products.front().name << '\n';
}
