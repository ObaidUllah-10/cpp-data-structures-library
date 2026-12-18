#include <cppds/cpp20/cpp20.hpp>
#include <stop_token>
#include <thread>

int main() {
    cppds::modern::BlockingQueue<int> queue(1);
    std::jthread producer([&](std::stop_token stop) { queue.push(42, stop); queue.close(); });
    const auto result = queue.pop();
    producer.join();
    return result == 42 && !queue.pop() ? 0 : 1;
}
