#pragma once
#include <algorithm>
#include <cstddef>
#include <functional>
#include <stdexcept>
#include <utility>
#include <vector>
namespace cppds {
// Static range minimum queries; overlapping blocks are valid because min is idempotent.
template <class T, class Compare = std::less<T>>
class SparseTable {
    std::vector<std::vector<T>> levels_;
    std::vector<std::size_t> logs_;
    Compare before_;
    const T& minimum(const T& a, const T& b) const { return before_(b, a) ? b : a; }
public:
    explicit SparseTable(const std::vector<T>& values, Compare compare = Compare{})
        : before_(std::move(compare)) {
        if (values.empty()) return;
        if (values.size() >= logs_.max_size()) throw std::length_error("SparseTable size");
        logs_.assign(values.size() + 1, 0);
        for (std::size_t i = 2; i < logs_.size(); ++i) logs_[i] = logs_[i / 2] + 1;
        levels_.push_back(values);
        for (std::size_t width = 2; width <= values.size();) {
            const auto half = width / 2;
            std::vector<T> level;
            level.reserve(values.size() - width + 1);
            for (std::size_t i = 0; i <= values.size() - width; ++i)
                level.push_back(minimum(levels_.back()[i], levels_.back()[i + half]));
            levels_.push_back(std::move(level));
            if (width > values.size() / 2) break;
            width *= 2;
        }
    }
    std::size_t size() const noexcept { return levels_.empty() ? 0 : levels_.front().size(); }
    T query(std::size_t begin, std::size_t end) const {
        if (begin >= end || end > size()) throw std::out_of_range("SparseTable requires nonempty range");
        const auto level = logs_[end - begin];
        const std::size_t width = std::size_t{1} << level;
        return minimum(levels_[level][begin], levels_[level][end - width]);
    }
};
}
