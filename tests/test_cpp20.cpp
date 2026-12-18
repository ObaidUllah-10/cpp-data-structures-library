#include "test_support.hpp"
#include "../projects/task_pipeline/pipeline.hpp"
#include <cppds/cpp20/cpp20.hpp>
#include <algorithm>
#include <array>
#include <atomic>
#include <deque>
#include <iostream>
#include <latch>
#include <memory>
#include <mutex>
#include <numeric>
#include <random>
#include <ranges>
#include <span>
#include <stop_token>
#include <thread>
#include <vector>

using cppds_test::expect_throw;
using cppds::modern::BlockingQueue;
using cppds::modern::Generator;
using cppds::modern::StaticRingBuffer;

template <class T, std::size_t N>
concept ValidRing = requires { typename StaticRingBuffer<T, N>; };
static_assert(ValidRing<int, 3> && !ValidRing<int, 0>);
static_assert(std::ranges::input_range<Generator<int>>);
static_assert(!std::ranges::forward_range<Generator<int>>);
static_assert(!std::copy_constructible<Generator<int>>);
constexpr bool compile_time_ring() {
    StaticRingBuffer<int, 1> ring;
    return ring.try_push(42) && !ring.try_push(7) && ring.try_pop() == 42 && !ring.try_pop();
}
static_assert(compile_time_ring());

Generator<int> numbers(int count) { for (int i = 0; i < count; ++i) co_yield i; }
Generator<int> late_error() { co_yield 1; throw std::runtime_error("coroutine failure"); }
Generator<int> early_error() { throw std::runtime_error("initial failure"); co_return; }
struct Lifetime {
    int* live;
    explicit Lifetime(int& count) : live(&count) { ++*live; }
    ~Lifetime() { --*live; }
};
Generator<int> owned_frame(std::unique_ptr<Lifetime> owner) {
    co_yield *owner->live;
    co_yield 2;
}

void range_and_ring_tests() {
    const std::array<int, 6> values{8, 1, 4, 1, 9, 3};
    CHECK(cppds::modern::smallest_k<int>(values, 3) == std::vector<int>({1, 1, 3}));
    CHECK(cppds::modern::smallest_k<int>(values, 2, std::greater<int>{}) == std::vector<int>({9, 8}));
    CHECK(cppds::modern::smallest_k<int>({}, 5).empty());
    CHECK(cppds::modern::smallest_k<int>(values, 0).empty());
    auto sorted = cppds::modern::smallest_k<int>(values, 100);
    CHECK(sorted.size() == values.size() && std::ranges::is_sorted(sorted));
    auto even = values | std::views::filter([](int value) { return value % 2 == 0; });
    CHECK(cppds::modern::collect(even) == std::vector<int>({8, 4}));
    auto owning = std::views::iota(0, 3) | std::views::transform([](int value) { return std::make_unique<int>(value); });
    auto pointers = cppds::modern::collect(owning);
    CHECK(pointers.size() == 3 && *pointers[2] == 2);

    StaticRingBuffer<int, 7> ring;
    std::deque<int> model;
    std::mt19937 random(44);
    for (int step = 0; step < 3000; ++step) {
        if (random() % 2 == 0) {
            const bool room = model.size() != 7;
            CHECK(ring.try_push(step) == room);
            if (room) model.push_back(step);
        } else {
            const auto value = ring.try_pop();
            CHECK(value.has_value() == !model.empty());
            if (value) { CHECK(*value == model.front()); model.pop_front(); }
        }
        CHECK(ring.size() == model.size());
        if (!model.empty()) CHECK(ring.front() == model.front());
    }
    while (ring.try_pop()) {}
    expect_throw<std::out_of_range>([&] { ring.front(); });
    StaticRingBuffer<std::unique_ptr<int>, 1> owner;
    CHECK(owner.try_push(std::make_unique<int>(8)));
    CHECK(**owner.try_pop() == 8);
}

void generator_tests() {
    auto range = numbers(5);
    CHECK(cppds::modern::collect(range) == std::vector<int>({0, 1, 2, 3, 4}));
    CHECK(range.begin() == range.end());
    auto empty = numbers(0); CHECK(empty.begin() == empty.end());
    auto original = numbers(3);
    auto position = original.begin(); CHECK(*position == 0);
    auto moved = std::move(original);
    CHECK(original.begin() == original.end());
    CHECK(*moved.begin() == 0); // begin does not resume a second time.
    ++position; CHECK(*position == 1); // Frame ownership transferred, not the frame itself.
    CHECK(cppds::modern::collect(moved) == std::vector<int>({1, 2}));
    auto failing = late_error(); auto it = failing.begin(); CHECK(*it == 1);
    expect_throw<std::runtime_error>([&] { ++it; }); CHECK(it == failing.end());
    expect_throw<std::out_of_range>([&] { ++it; });
    auto early = early_error(); expect_throw<std::runtime_error>([&] { early.begin(); });
    int live = 0;
    {
        auto owned = owned_frame(std::make_unique<Lifetime>(live));
        CHECK(live == 1);
        CHECK(*owned.begin() == 1);
    }
    CHECK(live == 0); // Early destruction frees suspended frame and owned arguments.
    {
        auto never_started = owned_frame(std::make_unique<Lifetime>(live));
        CHECK(live == 1);
    }
    CHECK(live == 0);
    auto assignment = numbers(1);
    assignment = numbers(2);
    CHECK(cppds::modern::collect(assignment) == std::vector<int>({0, 1}));
}

void queue_tests() {
    expect_throw<std::invalid_argument>([] { BlockingQueue<int> invalid(0); });
    BlockingQueue<int> queue(2);
    CHECK(queue.push(1) && queue.push(2));
    queue.close(); queue.close();
    CHECK(queue.closed() && !queue.push(3));
    CHECK(queue.pop() == 1 && queue.pop() == 2 && !queue.pop());
    BlockingQueue<std::unique_ptr<int>> owner(1);
    CHECK(owner.push(std::make_unique<int>(9)));
    CHECK(**owner.pop() == 9); owner.close();

    std::stop_source stopped;
    stopped.request_stop();
    BlockingQueue<int> cancelled(1);
    CHECK(!cancelled.push(1, stopped.get_token()));
    CHECK(cancelled.push(2));
    CHECK(!cancelled.pop(stopped.get_token()) && cancelled.size() == 1);
    CHECK(cancelled.pop() == 2);

    // No sleeps: a stop request is valid before or during entry into the wait.
    std::latch entered(1);
    std::atomic<bool> cancelled_read{false};
    std::jthread reader([&](std::stop_token stop) {
        entered.count_down(); cancelled_read = !cancelled.pop(stop).has_value();
    });
    entered.wait(); reader.request_stop(); reader.join(); CHECK(cancelled_read.load());

    CHECK(cancelled.push(7));
    std::latch producer_entered(1);
    std::atomic<bool> cancelled_write{false};
    std::jthread producer([&](std::stop_token stop) {
        producer_entered.count_down(); cancelled_write = !cancelled.push(8, stop);
    });
    producer_entered.wait(); producer.request_stop(); producer.join(); CHECK(cancelled_write.load());
    CHECK(cancelled.pop() == 7);

    BlockingQueue<int> closing(1);
    std::latch closing_entered(1);
    std::atomic<bool> drained{false};
    std::jthread closing_reader([&](std::stop_token stop) {
        closing_entered.count_down(); drained = !closing.pop(stop).has_value();
    });
    closing_entered.wait(); closing.close(); closing_reader.join(); CHECK(drained.load());

    // Multiple producers/consumers: every accepted ID must be delivered exactly once.
    BlockingQueue<int> shared(3);
    std::vector<int> received;
    received.reserve(1000);
    std::mutex results_mutex;
    std::vector<std::jthread> consumers, producers;
    for (int c = 0; c < 3; ++c) consumers.emplace_back([&](std::stop_token stop) {
        while (auto value = shared.pop(stop)) {
            std::lock_guard lock(results_mutex); received.push_back(*value);
        }
    });
    for (int p = 0; p < 4; ++p) producers.emplace_back([&, p](std::stop_token stop) {
        for (int i = 0; i < 250; ++i) if (!shared.push(p * 250 + i, stop)) break;
    });
    for (auto& thread : producers) thread.join();
    shared.close();
    for (auto& thread : consumers) thread.join();
    std::ranges::sort(received);
    CHECK(received.size() == 1000);
    for (std::size_t i = 0; i < received.size(); ++i) CHECK(received[i] == static_cast<int>(i));
}

void pipeline_tests() {
    CHECK(sample::pipeline::squares({}).empty());
    expect_throw<std::invalid_argument>([] { sample::pipeline::squares({}, 0); });
    const std::vector<int> invalid{10001};
    expect_throw<std::out_of_range>([&] { sample::pipeline::squares(invalid); });
    const std::vector<int> input{-10000, -3, 0, 4, 10000};
    for (std::size_t workers : {1U, 2U, 8U})
        CHECK(sample::pipeline::squares(input, workers) == std::vector<long long>({100000000, 9, 0, 16, 100000000}));
    std::vector<int> large(1000); std::iota(large.begin(), large.end(), -500);
    const auto result = sample::pipeline::squares(large, 4);
    for (std::size_t i = 0; i < large.size(); ++i) CHECK(result[i] == static_cast<long long>(large[i]) * large[i]);
}

int main() {
    try {
        range_and_ring_tests(); generator_tests(); queue_tests(); pipeline_tests();
        std::cout << "C++20 tests: " << cppds_test::checks << " checks passed\n";
    } catch (const std::exception& error) { std::cerr << error.what() << '\n'; return 1; }
}
