#include <array>
#include <deque>
#include <forward_list>
#include <iostream>
#include <list>
#include <string>
#include <vector>

int main() {
    std::array<int, 3> fixed{10, 20, 30};
    std::vector<int> dynamic(fixed.begin(), fixed.end());
    dynamic.push_back(40);
    std::deque<int> both_ends{20, 30};
    both_ends.push_front(10);
    both_ends.push_back(40);
    std::list<std::string> playlist{"intro", "outro"};
    playlist.insert(++playlist.begin(), "main song");
    std::forward_list<int> chain{2, 3};
    chain.push_front(1);

    std::cout << "vector:";
    for (int value : dynamic) std::cout << ' ' << value;
    std::cout << "\ndeque endpoints: " << both_ends.front() << ' ' << both_ends.back();
    std::cout << "\nplaylist:";
    for (const auto& song : playlist) std::cout << " [" << song << ']';
    std::cout << "\nforward_list:";
    for (int value : chain) std::cout << ' ' << value;
    std::cout << '\n';
}
