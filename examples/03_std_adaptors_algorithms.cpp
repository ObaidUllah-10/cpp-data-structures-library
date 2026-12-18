#include <algorithm>
#include <functional>
#include <iostream>
#include <iterator>
#include <numeric>
#include <queue>
#include <stack>
#include <vector>

int main() {
    std::stack<int> undo;
    undo.push(10); undo.push(20);
    std::queue<int> jobs;
    jobs.push(10); jobs.push(20);
    std::priority_queue<int> highest_first;
    for (int value : {4, 9, 2}) highest_first.push(value);
    std::priority_queue<int, std::vector<int>, std::greater<int>> lowest_first;
    for (int value : {4, 9, 2}) lowest_first.push(value);
    std::cout << "stack: " << undo.top() << "; queue: " << jobs.front()
              << "; max heap: " << highest_first.top() << "; min heap: " << lowest_first.top() << '\n';

    std::vector<int> values{5, 1, 3, 3, 2};
    std::sort(values.begin(), values.end());
    values.erase(std::unique(values.begin(), values.end()), values.end());
    // C++17 erase-remove idiom; remove_if alone does not shrink the container.
    values.erase(std::remove_if(values.begin(), values.end(), [](int x) { return x % 2 == 0; }), values.end());
    std::vector<int> squares;
    std::transform(values.begin(), values.end(), std::back_inserter(squares), [](int x) { return x * x; });
    std::cout << "sorted odd values:";
    for (int value : values) std::cout << ' ' << value;
    std::cout << "\nsquare sum: " << std::accumulate(squares.begin(), squares.end(), 0)
              << "; found 3: " << std::boolalpha << std::binary_search(values.begin(), values.end(), 3) << '\n';
}
