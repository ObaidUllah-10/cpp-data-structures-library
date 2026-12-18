#pragma once
#include <cppds/cpp20/blocking_queue.hpp>
#include <algorithm>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <stop_token>
#include <thread>
#include <vector>

namespace sample::pipeline {
struct Job { std::size_t index; int value; };

inline std::vector<long long> squares(std::span<const int> input, std::size_t worker_count = 2) {
    if (worker_count == 0) throw std::invalid_argument("worker count must be positive");
    // This teaching workload deliberately bounds multiplication and worker creation.
    for (int value : input) if (value < -10000 || value > 10000)
        throw std::out_of_range("pipeline values must be in [-10000,10000]");
    if (input.empty()) return {};
    worker_count = std::min({worker_count, input.size(), std::size_t{32}});
    cppds::modern::BlockingQueue<Job> jobs(4);
    std::vector<long long> output(input.size());
    std::vector<std::jthread> workers;
    // Destruction order: workers join before output/jobs are destroyed, including on failure.
    workers.reserve(worker_count);
    for (std::size_t i = 0; i < worker_count; ++i) workers.emplace_back([&](std::stop_token stop) {
        while (auto job = jobs.pop(stop)) {
            // Each job owns a distinct result slot. The vector is never resized here.
            output[job->index] = static_cast<long long>(job->value) * job->value;
        }
    });
    for (std::size_t i = 0; i < input.size(); ++i) jobs.push({i, input[i]});
    jobs.close(); // Reject new jobs, but drain already queued work.
    for (auto& worker : workers) worker.join(); // Do not request stop before the drain finishes.
    return output;
}
} // namespace sample::pipeline
