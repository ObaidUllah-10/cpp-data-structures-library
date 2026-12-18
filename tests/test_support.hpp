#pragma once
#include <cstddef>
#include <stdexcept>
#include <string>
#include <utility>

namespace cppds_test {
inline std::size_t checks = 0; // Only use CHECK from the test runner's main thread.
inline void check(bool condition, const char* expression, int line) {
    ++checks;
    if (!condition) throw std::runtime_error("line " + std::to_string(line) + ": " + expression);
}
template <class Exception, class Function>
void expect_throw(Function&& function) {
    bool caught = false;
    try { std::forward<Function>(function)(); } catch (const Exception&) { caught = true; }
    check(caught, "expected exception", 0);
}
}
#define CHECK(...) ::cppds_test::check(static_cast<bool>((__VA_ARGS__)), #__VA_ARGS__, __LINE__)
