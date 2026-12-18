#include <cppds/avl_tree.hpp>
#include <cppds/binary_heap.hpp>
#include <cppds/binary_search_tree.hpp>
#include <functional>
#include <iostream>
#include <vector>

int main() {
    cppds::BinarySearchTree<int> bst;
    cppds::AVLTree<int> avl;
    for (int value : {1, 2, 3, 4, 5, 6, 7}) { bst.insert(value); avl.insert(value); }
    bst.erase(4); avl.erase(4);
    std::cout << "sorted keys:";
    for (int value : avl.inorder()) std::cout << ' ' << value;
    std::cout << "\nAVL height: " << avl.height() << "; balanced: " << std::boolalpha << avl.is_balanced();
    cppds::BinaryHeap<int> min_heap(std::vector<int>{8, 3, 6, 1});
    std::cout << "\nmin-heap removal order:";
    while (!min_heap.empty()) { std::cout << ' ' << min_heap.top(); min_heap.pop(); }
    cppds::BinaryHeap<int, std::greater<int>> max_heap;
    max_heap.push(4); max_heap.push(9);
    std::cout << "\ncustom max-heap top: " << max_heap.top() << '\n';
}
