#include <cppds/hash_map.hpp>
#include <cppds/trie.hpp>
#include <iostream>
#include <sstream>
#include <string>

int main() {
    cppds::HashMap<std::string, int> counts;
    std::istringstream input("learn build test learn test learn");
    std::string word;
    while (input >> word) {
        const auto* count = counts.find(word);
        counts.insert_or_assign(word, count ? *count + 1 : 1);
    }
    std::cout << "learn: " << counts.at("learn") << "; unique words: " << counts.size() << '\n';
    cppds::Trie dictionary;
    for (const auto& text : {"car", "cart", "cat"}) dictionary.insert(text);
    std::cout << std::boolalpha << "prefix ca: " << dictionary.starts_with("ca")
              << "; exact ca: " << dictionary.contains("ca") << '\n';
    dictionary.erase("car");
    std::cout << "car after erase: " << dictionary.contains("car")
              << "; cart survives: " << dictionary.contains("cart") << '\n';
}
