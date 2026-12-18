#pragma once
#include <algorithm>
#include <concepts>
#include <cstddef>
#include <functional>
#include <iterator>
#include <ranges>
#include <span>
#include <utility>
#include <vector>

namespace cppds::modern {

// C++20 has views, but std::ranges::to is a C++23 facility.
// This materializes values and requires them to be constructible from the range reference.
template <std::ranges::input_range R>
requires std::constructible_from<std::ranges::range_value_t<R>, std::ranges::range_reference_t<R>>
auto collect(R&& range) {
    std::vector<std::ranges::range_value_t<R>> result;
    if constexpr (std::ranges::sized_range<R>) result.reserve(std::ranges::size(range));
    for (auto&& value : range) result.emplace_back(std::forward<decltype(value)>(value));
    return result;
}

// Copy a non-owning input view and return the first k values in comparator order.
template <std::copyable T, class Compare = std::ranges::less>
requires std::sortable<typename std::vector<T>::iterator, Compare>
std::vector<T> smallest_k(std::span<const T> input, std::size_t k, Compare compare = {}) {
    if (k == 0 || input.empty()) return {};
    std::vector<T> values(input.begin(), input.end());
    k = std::min(k, values.size());
    const auto middle = values.begin() + static_cast<typename std::vector<T>::difference_type>(k);
    std::ranges::partial_sort(values, middle, compare);
    values.erase(middle, values.end()); // Does not require default-constructible T.
    return values;
}
} // namespace cppds::modern
