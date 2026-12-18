#pragma once
#include <cppds/fenwick_tree.hpp>
#include <cppds/segment_tree.hpp>
#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace sample::sales {
struct Maximum { long long operator()(long long a, long long b) const noexcept { return std::max(a, b); } };

class SalesLedger {
    std::vector<long long> days_;
    cppds::FenwickTree<long long> totals_;
    cppds::SegmentTree<long long, Maximum> peaks_;
    static std::vector<long long> validate(std::vector<long long> values) {
        long long sum = 0;
        for (auto value : values) {
            if (value < 0) throw std::invalid_argument("sales must be nonnegative");
            if (value > std::numeric_limits<long long>::max() - sum) throw std::overflow_error("sales total overflow");
            sum += value;
        }
        return values;
    }
public:
    explicit SalesLedger(std::vector<long long> values)
        : days_(validate(std::move(values))), totals_(days_), peaks_(days_, 0) {}
    std::size_t size() const noexcept { return days_.size(); }
    void correct(std::size_t day, long long amount) {
        const auto old = days_.at(day);
        if (amount < 0) throw std::invalid_argument("sales must be nonnegative");
        const auto remaining = totals_.prefix_sum(size()) - old;
        if (amount > std::numeric_limits<long long>::max() - remaining) throw std::overflow_error("sales total overflow");
        totals_.add(day, amount - old);
        peaks_.set(day, amount);
        days_[day] = amount;
    }
    long long total(std::size_t begin, std::size_t end) const { return totals_.range_sum(begin, end); }
    long long peak(std::size_t begin, std::size_t end) const { return peaks_.query(begin, end); }
};
} // namespace sample::sales
