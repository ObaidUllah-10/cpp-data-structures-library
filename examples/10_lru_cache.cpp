#include <cppds/lru_cache.hpp>
#include <iostream>
#include <string>

int main() {
    cppds::LRUCache<int, std::string> pages(2);
    pages.put(1, "home"); pages.put(2, "about");
    if (const auto* value = pages.get(1)) std::cout << "visit: " << *value << '\n';
    pages.put(3, "contact"); // Page 2 was least recently used.
    std::cout << std::boolalpha << "page 2 cached: " << (pages.peek(2) != nullptr)
              << "; page 1 cached: " << (pages.peek(1) != nullptr) << '\n';
    pages.put(1, "updated home");
    std::cout << "page 1: " << *pages.peek(1) << '\n';
}
