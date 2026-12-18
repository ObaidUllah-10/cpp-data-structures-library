#include <algorithm>
#include <array>
#include <cstddef>
#include <iostream>
#include <memory_resource>
#include <string>
#include <vector>

int main() {
    // PMR is C++17; this advanced example combines it with C++20 ranges algorithms.
    alignas(std::max_align_t) std::array<std::byte, 4096> storage{};
    std::pmr::monotonic_buffer_resource arena(storage.data(), storage.size(), std::pmr::null_memory_resource());
    // Nested pmr::string objects use the same resource via allocator propagation.
    std::pmr::vector<std::pmr::string> labels(&arena);
    labels.reserve(3);
    labels.emplace_back("graph"); labels.emplace_back("array"); labels.emplace_back("trie");
    std::ranges::sort(labels);
    std::cout << "Arena-backed labels:";
    for (const auto& label : labels) std::cout << ' ' << label;
    std::cout << "\nFixed arena bytes: " << storage.size() << '\n';
    // Destruction order matters: labels, then arena, then backing storage.
}
