#include <cppds/cppds.hpp>
#include <vector>

int main() {
    cppds::AVLTree<int> tree;
    tree.insert(3); tree.insert(1); tree.insert(2);
    cppds::FenwickTree<> sums(std::vector<long long>{1, 2, 3});
    return tree.inorder() == std::vector<int>({1, 2, 3}) && sums.range_sum(0, 3) == 6 ? 0 : 1;
}
