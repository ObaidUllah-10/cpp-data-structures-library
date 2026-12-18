#include <iostream>
#include <map>
#include <set>
#include <string>
#include <unordered_map>
#include <unordered_set>

int main() {
    std::map<std::string, int> scores{{"Ali", 90}, {"Sara", 95}};
    scores.insert_or_assign("Ali", 93);
    for (const auto& [name, score] : scores) std::cout << name << ": " << score << '\n';

    std::set<int> unique{3, 1, 3, 2};
    std::multiset<int> duplicates{3, 1, 3, 2};
    std::multimap<std::string, std::string> tags{{"cpp", "containers"}, {"cpp", "algorithms"}};
    std::cout << "unique count: " << unique.size() << "; number of 3s: " << duplicates.count(3) << '\n';
    const auto [first, last] = tags.equal_range("cpp");
    for (auto it = first; it != last; ++it) std::cout << "cpp tag: " << it->second << '\n';

    std::unordered_map<std::string, int> frequency;
    for (const auto& word : {"learn", "build", "learn"}) ++frequency[word];
    // Do not rely on hash iteration order. Query known keys for deterministic output.
    std::unordered_set<std::string> seen{"learn", "build", "learn"};
    std::cout << "learn frequency: " << frequency.at("learn") << "; seen: " << seen.size() << '\n';
    std::unordered_multiset<int> repeated{7, 7, 9};
    std::unordered_multimap<int, std::string> groups{{1, "A"}, {1, "B"}};
    std::cout << "repeated 7s: " << repeated.count(7) << "; group 1: " << groups.count(1) << '\n';
}
