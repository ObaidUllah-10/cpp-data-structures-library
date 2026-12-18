#include <cppds/circular_queue.hpp>
#include <cppds/dynamic_array.hpp>
#include <cppds/linked_list.hpp>
#include <cppds/queue.hpp>
#include <cppds/stack.hpp>
#include <iostream>
#include <string>

int main() {
    cppds::DynamicArray<int> values{10, 20, 30};
    values.push_back(values[0]); // Safe even when growth reallocates storage.
    std::cout << "dynamic array:";
    for (int value : values) std::cout << ' ' << value;
    cppds::LinkedList<int> list;
    for (int value : {1, 2, 3}) list.push_back(value);
    list.reverse(); list.erase_first(2);
    std::cout << "\nreversed list:";
    for (int value : list.to_vector()) std::cout << ' ' << value;
    cppds::Stack<std::string> undo;
    undo.push("typed A"); undo.push("typed B");
    std::cout << "\nundo: " << undo.top(); undo.pop();
    cppds::Queue<std::string> jobs;
    jobs.push("first"); jobs.push("second");
    std::cout << "\nnext job: " << jobs.front(); jobs.pop();
    cppds::CircularQueue<int> buffer(2);
    buffer.push(7); buffer.push(8);
    std::cout << "\nfull buffer accepts 9: " << std::boolalpha << buffer.push(9);
    buffer.pop(); buffer.push(9);
    std::cout << "; front after wraparound: " << buffer.front() << '\n';
}
