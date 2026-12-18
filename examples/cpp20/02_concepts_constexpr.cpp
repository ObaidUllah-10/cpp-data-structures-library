#include <cppds/cpp20/static_ring_buffer.hpp>
#include <bit>
#include <compare>
#include <concepts>
#include <cstddef>
#include <iostream>

// consteval requires the call to be evaluated during compilation.
consteval std::size_t storage_capacity(std::size_t requested) {
    if (requested == 0 || requested > 1024) throw "capacity must be in [1,1024]";
    return std::bit_ceil(requested);
}
struct Version {
    int major, minor;
    auto operator<=>(const Version&) const = default; // Lexicographic ordering + equality.
};
static_assert(std::totally_ordered<Version>);
static_assert(Version{2, 0} > Version{1, 9});

constexpr bool ring_contract() {
    cppds::modern::StaticRingBuffer<int, 2> queue;
    if (!queue.try_push(7) || !queue.try_push(8) || queue.try_push(9)) return false;
    if (queue.try_pop() != 7 || !queue.try_push(9)) return false;
    return queue.try_pop() == 8 && queue.try_pop() == 9 && !queue.try_pop();
}
static_assert(ring_contract());

int main() {
    cppds::modern::StaticRingBuffer<int, storage_capacity(3)> queue;
    queue.try_push(10); queue.try_push(20);
    std::cout << "Compile-time capacity: " << queue.capacity() << "\nFIFO:";
    while (auto item = queue.try_pop()) std::cout << ' ' << *item;
    std::cout << "\nVersion 2.0 > 1.9: " << std::boolalpha << (Version{2, 0} > Version{1, 9}) << '\n';
}
