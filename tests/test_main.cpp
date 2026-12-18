#include <cppds/cppds.hpp>
#include <algorithm>
#include <cmath>
#include <deque>
#include <functional>
#include <iostream>
#include <limits>
#include <memory>
#include <numeric>
#include <queue>
#include <random>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

namespace {
std::size_t checks = 0;
void check(bool condition, const char* expression, int line) {
    ++checks;
    if (!condition) throw std::runtime_error("line " + std::to_string(line) + ": " + expression);
}
#define CHECK(...) check(static_cast<bool>((__VA_ARGS__)), #__VA_ARGS__, __LINE__)
template <class Exception, class Function>
void throws(Function function) {
    bool caught = false;
    try { function(); } catch (const Exception&) { caught = true; }
    CHECK(caught);
}

struct Tracked {
    static int live;
    static int copies_left;
    int value;
    explicit Tracked(int v) : value(v) { ++live; }
    Tracked(const Tracked& other) : value(other.value) {
        if (copies_left == 0) throw std::runtime_error("injected copy failure");
        if (copies_left > 0) --copies_left;
        ++live;
    }
    Tracked(Tracked&& other) noexcept(false) : value(other.value) { ++live; }
    ~Tracked() { --live; }
};
int Tracked::live = 0;
int Tracked::copies_left = -1;

void dynamic_array() {
    cppds::DynamicArray<int> actual;
    std::vector<int> expected;
    std::mt19937 random(101);
    throws<std::out_of_range>([&] { actual.pop_back(); });
    throws<std::out_of_range>([&] { actual.at(0); });
    throws<std::out_of_range>([&] { actual.back(); });
    for (int step = 0; step < 3000; ++step) {
        if (expected.empty() || random() % 3 != 0) {
            const int value = static_cast<int>(random() % 1000);
            actual.push_back(value); expected.push_back(value);
        } else { actual.pop_back(); expected.pop_back(); }
        CHECK(actual.size() == expected.size());
        for (std::size_t i = 0; i < expected.size(); ++i) CHECK(actual[i] == expected[i]);
    }
    cppds::DynamicArray<std::string> alias{"a"};
    alias.push_back(alias[0]);
    CHECK(alias[0] == "a" && alias[1] == "a");
    auto copy = alias;
    copy[0] = "b"; CHECK(alias[0] == "a");
    auto moved = std::move(copy);
    CHECK(copy.empty() && moved[0] == "b");
    copy.push_back("reused");
    auto* alias_self = &alias;
    alias = *alias_self; CHECK(alias.size() == 2);
    cppds::DynamicArray<std::unique_ptr<int>> pointers;
    pointers.push_back(std::make_unique<int>(42));
    pointers.push_back(std::make_unique<int>(7));
    CHECK(*pointers[0] == 42);
    {
        cppds::DynamicArray<Tracked> tracked;
        tracked.push_back(Tracked(1)); tracked.push_back(Tracked(2));
        const auto old_capacity = tracked.capacity();
        Tracked::copies_left = 1;
        throws<std::runtime_error>([&] { tracked.reserve(20); });
        CHECK(tracked.size() == 2 && tracked.capacity() == old_capacity);
        CHECK(tracked[0].value == 1 && tracked[1].value == 2 && Tracked::live == 2);
        Tracked::copies_left = 1;
        throws<std::runtime_error>([&] { cppds::DynamicArray<Tracked> failed(tracked); });
        CHECK(Tracked::live == 2);
        Tracked::copies_left = -1;
        tracked.clear(); CHECK(Tracked::live == 0);
    }
    CHECK(Tracked::live == 0);
}

void linked_list() {
    cppds::LinkedList<int> list;
    std::deque<int> reference;
    std::mt19937 random(202);
    throws<std::out_of_range>([&] { list.front(); });
    throws<std::out_of_range>([&] { list.back(); });
    throws<std::out_of_range>([&] { list.pop_front(); });
    for (int step = 0; step < 3000; ++step) {
        const int value = static_cast<int>(random() % 30);
        switch (random() % 5) {
        case 0: list.push_front(value); reference.push_front(value); break;
        case 1: list.push_back(value); reference.push_back(value); break;
        case 2:
            if (!reference.empty()) { list.pop_front(); reference.pop_front(); }
            break;
        case 3: {
            const auto found = std::find(reference.begin(), reference.end(), value);
            CHECK(list.erase_first(value) == (found != reference.end()));
            if (found != reference.end()) reference.erase(found);
            break;
        }
        default: list.reverse(); std::reverse(reference.begin(), reference.end());
        }
        CHECK(list.size() == reference.size());
        CHECK(list.to_vector() == std::vector<int>(reference.begin(), reference.end()));
        CHECK(list.contains(value) == (std::find(reference.begin(), reference.end(), value) != reference.end()));
        if (!reference.empty()) CHECK(list.front() == reference.front() && list.back() == reference.back());
    }
    auto copy = list; copy.push_back(999); CHECK(copy.size() == list.size() + 1);
    auto moved = std::move(copy); CHECK(copy.empty()); copy.push_back(1); CHECK(copy.back() == 1);
    list.clear(); list.push_back(1); CHECK(list.erase_first(1) && list.empty());
    list.push_back(2); CHECK(list.front() == 2 && list.back() == 2);
    auto* list_self = &list;
    list = *list_self; CHECK(list.front() == 2);
    // Exercises iterative destruction on a chain that would exhaust recursive teardown.
    cppds::LinkedList<int> long_list;
    for (int i = 0; i < 100000; ++i) long_list.push_back(i);
    long_list.clear(); CHECK(long_list.empty());
}

void adaptors() {
    cppds::Stack<int> stack;
    cppds::Queue<int> queue;
    for (int i = 0; i < 100; ++i) { stack.push(i); queue.push(i); }
    CHECK(stack.size() == 100 && queue.back() == 99);
    for (int i = 0; i < 100; ++i) {
        CHECK(stack.top() == 99 - i && queue.front() == i);
        stack.pop(); queue.pop();
    }
    CHECK(stack.empty() && queue.empty());
    throws<std::out_of_range>([&] { stack.top(); });
    throws<std::out_of_range>([&] { stack.pop(); });
    throws<std::out_of_range>([&] { queue.front(); });
    throws<std::out_of_range>([&] { queue.back(); });
    throws<std::out_of_range>([&] { queue.pop(); });
    cppds::CircularQueue<int> ring(7);
    std::deque<int> reference;
    std::mt19937 random(303);
    for (int step = 0; step < 5000; ++step) {
        if (random() % 2 == 0) {
            const bool room = reference.size() < 7;
            CHECK(ring.push(step) == room);
            if (room) reference.push_back(step);
        } else if (!reference.empty()) { ring.pop(); reference.pop_front(); }
        CHECK(ring.size() == reference.size());
        CHECK(ring.full() == (reference.size() == 7));
        if (!reference.empty()) CHECK(ring.front() == reference.front());
    }
    auto copy = ring;
    auto moved = std::move(copy); CHECK(copy.capacity() == 0 && copy.empty());
    CHECK(moved.size() == ring.size());
    cppds::CircularQueue<int> zero(0); CHECK(zero.empty() && zero.full() && !zero.push(1));
    throws<std::out_of_range>([&] { zero.front(); });
    throws<std::out_of_range>([&] { zero.pop(); });
    cppds::CircularQueue<std::unique_ptr<int>> owning(1);
    CHECK(owning.push(std::make_unique<int>(8)) && *owning.front() == 8);
}

void heap() {
    cppds::BinaryHeap<int> heap;
    std::priority_queue<int, std::vector<int>, std::greater<int>> reference;
    std::mt19937 random(404);
    throws<std::out_of_range>([&] { heap.top(); });
    throws<std::out_of_range>([&] { heap.pop(); });
    for (int step = 0; step < 5000; ++step) {
        if (reference.empty() || random() % 3 != 0) {
            const int value = static_cast<int>(random() % 100);
            heap.push(value); reference.push(value);
        } else { CHECK(heap.top() == reference.top()); heap.pop(); reference.pop(); }
        CHECK(heap.size() == reference.size());
        if (!reference.empty()) CHECK(heap.top() == reference.top());
    }
    cppds::BinaryHeap<int, std::greater<int>> max_heap(std::vector<int>{2, 8, 1, 8, 4});
    for (int expected : {8, 8, 4, 2, 1}) { CHECK(max_heap.top() == expected); max_heap.pop(); }
    CHECK(max_heap.empty());
    cppds::BinaryHeap<int> empty(std::vector<int>{}); CHECK(empty.empty());
}

template <class Tree>
void tree_model(Tree& tree) {
    std::set<int> reference;
    std::mt19937 random(505);
    for (int step = 0; step < 4000; ++step) {
        const int value = static_cast<int>(random() % 500);
        if (random() % 2 == 0) CHECK(tree.insert(value) == reference.insert(value).second);
        else CHECK(tree.erase(value) == (reference.erase(value) != 0));
        CHECK(tree.size() == reference.size());
        CHECK(tree.contains(value) == (reference.count(value) != 0));
        CHECK(tree.inorder() == std::vector<int>(reference.begin(), reference.end()));
    }
    for (int value : reference) CHECK(tree.erase(value));
    CHECK(tree.empty()); CHECK(!tree.erase(99));
}
void trees() {
    cppds::BinarySearchTree<int> bst; tree_model(bst);
    cppds::AVLTree<int> avl; tree_model(avl);
    for (int i = 0; i < 2000; ++i) { avl.insert(i); CHECK(avl.is_balanced()); }
    CHECK(avl.height() <= 16);
    for (int i = 0; i < 2000; i += 2) { CHECK(avl.erase(i)); CHECK(avl.is_balanced()); }
    std::mt19937 random(506);
    for (int i = 0; i < 3000; ++i) {
        const int key = static_cast<int>(random() % 2000);
        if (random() % 2 == 0) avl.insert(key); else avl.erase(key);
        CHECK(avl.is_balanced());
    }
    avl.clear(); CHECK(avl.height() == 0 && avl.empty());
    for (const auto& rotation : std::vector<std::vector<int>>{{3, 2, 1}, {1, 2, 3}, {3, 1, 2}, {1, 3, 2}}) {
        for (int value : rotation) avl.insert(value);
        CHECK(avl.height() == 2 && avl.is_balanced()); avl.clear();
    }
    cppds::AVLTree<int, std::greater<int>> descending;
    descending.insert(1); descending.insert(3); descending.insert(2);
    CHECK(descending.inorder() == std::vector<int>({3, 2, 1}));
    CHECK(descending.erase(2) && descending.is_balanced());
    for (int i = 0; i < 4000; ++i) bst.insert(i);
    CHECK(bst.inorder().size() == 4000); bst.clear(); CHECK(bst.empty());
    for (int value : {8, 4, 12, 10, 14, 9, 11}) bst.insert(value);
    CHECK(bst.erase(8)); CHECK(bst.inorder() == std::vector<int>({4, 9, 10, 11, 12, 14}));
}

struct Collide { std::size_t operator()(int) const noexcept { return 0; } };
void hashing() {
    cppds::HashMap<int, int, Collide> map(0);
    std::unordered_map<int, int> reference;
    std::mt19937 random(606);
    for (int step = 0; step < 4000; ++step) {
        const int key = static_cast<int>(random() % 100);
        if (random() % 3 != 0) {
            const bool inserted = reference.count(key) == 0;
            CHECK(map.insert_or_assign(key, step) == inserted); reference[key] = step;
        } else CHECK(map.erase(key) == (reference.erase(key) != 0));
        CHECK(map.size() == reference.size());
        CHECK(map.load_factor() <= 1.0);
        for (const auto& [k, value] : reference) CHECK(map.at(k) == value);
    }
    auto copy = map; copy.insert_or_assign(1000, 7); CHECK(!map.contains(1000));
    cppds::HashMap<int, int, Collide> assigned; assigned = copy;
    CHECK(assigned.at(1000) == 7);
    map.clear(); CHECK(map.empty() && map.find(0) == nullptr);
    throws<std::out_of_range>([&] { map.at(0); });
    map.insert_or_assign(1, 2); CHECK(map.at(1) == 2);
}

void trie() {
    cppds::Trie trie;
    CHECK(!trie.starts_with(""));
    CHECK(trie.insert("") && trie.contains("") && trie.starts_with(""));
    CHECK(!trie.insert("")); CHECK(trie.erase(""));
    for (const auto& word : {"car", "cart", "cat", "dog"}) CHECK(trie.insert(word));
    CHECK(!trie.contains("ca") && trie.starts_with("ca"));
    CHECK(trie.erase("car") && trie.contains("cart"));
    CHECK(trie.erase("cart") && !trie.starts_with("car"));
    CHECK(!trie.erase("missing"));
    const std::string bytes("a\0b", 3);
    CHECK(trie.insert(bytes) && trie.contains(bytes));
    auto copy = trie; copy.clear(); CHECK(copy.empty() && !trie.empty());
    std::set<std::string> reference;
    trie.clear();
    std::mt19937 random(707);
    for (int i = 0; i < 3000; ++i) {
        std::string word;
        const auto length = random() % 8;
        for (std::size_t j = 0; j < length; ++j) word += static_cast<char>('a' + random() % 4);
        if (random() % 2 == 0) CHECK(trie.insert(word) == reference.insert(word).second);
        else CHECK(trie.erase(word) == (reference.erase(word) != 0));
        CHECK(trie.contains(word) == (reference.count(word) != 0));
        CHECK(trie.size() == reference.size());
        const auto prefix = word.substr(0, word.size() / 2);
        const bool exists = std::any_of(reference.begin(), reference.end(), [&](const std::string& s) {
            return s.compare(0, prefix.size(), prefix) == 0;
        });
        CHECK(trie.starts_with(prefix) == exists);
    }
}

void ranges() {
    std::mt19937 random(808);
    for (std::size_t count : {std::size_t{0}, std::size_t{1}, std::size_t{7}, std::size_t{32}}) {
        std::vector<long long> values(count);
        for (auto& value : values) value = static_cast<int>(random() % 100) - 50;
        cppds::FenwickTree<long long> fenwick(values);
        cppds::SegmentTree<long long> segment(values);
        cppds::SparseTable<long long> sparse(values);
        for (std::size_t left = 0; left <= count; ++left) for (auto right = left; right <= count; ++right) {
            const auto sum = std::accumulate(values.begin() + left, values.begin() + right, 0LL);
            CHECK(fenwick.range_sum(left, right) == sum && segment.query(left, right) == sum);
            if (left < right) CHECK(sparse.query(left, right) == *std::min_element(values.begin() + left, values.begin() + right));
        }
        for (int step = 0; count != 0 && step < 1000; ++step) {
            const auto index = random() % count;
            const int delta = static_cast<int>(random() % 21) - 10;
            values[index] += delta; fenwick.add(index, delta); segment.set(index, values[index]);
            const auto left = random() % (count + 1);
            const auto right = left + random() % (count - left + 1);
            const auto sum = std::accumulate(values.begin() + left, values.begin() + right, 0LL);
            CHECK(fenwick.range_sum(left, right) == sum && segment.query(left, right) == sum);
        }
        throws<std::out_of_range>([&] { fenwick.add(count, 1); });
        throws<std::out_of_range>([&] { fenwick.prefix_sum(count + 1); });
        throws<std::out_of_range>([&] { fenwick.range_sum(1, 0); });
        throws<std::out_of_range>([&] { segment.set(count, 1); });
        throws<std::out_of_range>([&] { segment.query(0, count + 1); });
        throws<std::out_of_range>([&] { sparse.query(0, 0); });
        throws<std::out_of_range>([&] { sparse.query(0, count + 1); });
    }
    cppds::SegmentTree<std::string> strings(std::vector<std::string>{"a", "b", "c", "d", "e"});
    for (std::size_t left = 0; left <= 5; ++left) for (auto right = left; right <= 5; ++right)
        CHECK(strings.query(left, right) == std::string("abcde").substr(left, right - left));
    strings.set(2, "X"); CHECK(strings.query(1, 4) == "bXd");
    const auto minimum = [](int a, int b) { return std::min(a, b); };
    cppds::SegmentTree<int, decltype(minimum)> mins({5, 2, 7}, std::numeric_limits<int>::max(), minimum);
    CHECK(mins.query(0, 3) == 2); mins.set(1, 9); CHECK(mins.query(0, 3) == 5);
    cppds::SparseTable<int, std::greater<int>> maximum({5, 2, 7}); CHECK(maximum.query(0, 3) == 7);
}

void disjoint_set() {
    cppds::DisjointSet sets(40);
    std::vector<int> labels(40); std::iota(labels.begin(), labels.end(), 0);
    std::mt19937 random(909);
    for (int step = 0; step < 500; ++step) {
        const auto a = random() % 40, b = random() % 40;
        const int old_label = labels[b], new_label = labels[a];
        CHECK(sets.unite(a, b) == (old_label != new_label));
        for (auto& label : labels) if (label == old_label) label = new_label;
        CHECK(sets.component_size(a) == static_cast<std::size_t>(std::count(labels.begin(), labels.end(), labels[a])));
        CHECK(sets.components() == std::set<int>(labels.begin(), labels.end()).size());
        for (std::size_t i = 0; i < 40; ++i) CHECK(sets.connected(a, i) == (labels[a] == labels[i]));
    }
    throws<std::out_of_range>([&] { sets.find(40); });
    auto moved = std::move(sets); CHECK(sets.size() == 0 && sets.components() == 0);
    CHECK(moved.components() == 1);
    cppds::DisjointSet empty(0); CHECK(empty.components() == 0);
    throws<std::out_of_range>([&] { empty.unite(0, 0); });
}

void graphs() {
    cppds::Graph graph(6);
    graph.add_edge(0, 1, 4); graph.add_edge(0, 2, 1); graph.add_edge(2, 1, 2);
    graph.add_edge(1, 3, 1); graph.add_edge(3, 4, 3);
    CHECK(graph.bfs(0) == std::vector<std::size_t>({0, 1, 2, 3, 4}));
    const auto dfs = graph.dfs(0);
    CHECK(std::set<std::size_t>(dfs.begin(), dfs.end()) == std::set<std::size_t>({0, 1, 2, 3, 4}));
    CHECK(graph.shortest_path(0, 4) == std::optional<std::vector<std::size_t>>({{0, 1, 3, 4}}));
    CHECK(!graph.shortest_path(0, 5));
    CHECK(graph.shortest_path(2, 2) == std::optional<std::vector<std::size_t>>({{2}}));
    const auto distances = graph.dijkstra(0);
    CHECK(distances[4] == 7 && !distances[5]);
    throws<std::out_of_range>([&] { graph.add_edge(0, 6); });
    throws<std::out_of_range>([&] { graph.bfs(6); });
    throws<std::out_of_range>([&] { graph.dfs(6); });
    throws<std::out_of_range>([&] { graph.neighbors(6); });
    throws<std::invalid_argument>([&] { graph.topological_sort(); });
    cppds::Graph directed(5, true);
    directed.add_edge(0, 2); directed.add_edge(1, 2); directed.add_edge(2, 3);
    const auto order = directed.topological_sort(); CHECK(order && order->size() == 5);
    std::vector<std::size_t> positions(5);
    for (std::size_t i = 0; i < order->size(); ++i) positions[(*order)[i]] = i;
    for (std::size_t i = 0; i < 5; ++i) for (const auto& edge : directed.neighbors(i)) CHECK(positions[i] < positions[edge.to]);
    directed.add_edge(3, 0); CHECK(!directed.topological_sort());
    cppds::Graph loop(1, true); loop.add_edge(0, 0); CHECK(!loop.topological_sort());
    cppds::Graph empty(0, true); CHECK(empty.topological_sort()->empty());
    throws<std::out_of_range>([&] { empty.dijkstra(0); });
    cppds::Graph negative(3, true); negative.add_edge(1, 2, -1);
    throws<std::invalid_argument>([&] { negative.dijkstra(0); });
    cppds::Graph overflow(3, true);
    overflow.add_edge(0, 1, std::numeric_limits<long long>::max());
    CHECK(overflow.dijkstra(0)[1] == std::numeric_limits<long long>::max());
    overflow.add_edge(1, 2, 1);
    throws<std::overflow_error>([&] { overflow.dijkstra(0); });
    // Differential Dijkstra checks against Floyd-Warshall on random directed graphs.
    std::mt19937 random(1001);
    for (int trial = 0; trial < 50; ++trial) {
        constexpr std::size_t n = 8;
        constexpr long long infinity = 1000000;
        cppds::Graph sample(n, true);
        std::vector<std::vector<long long>> all(n, std::vector<long long>(n, infinity));
        for (std::size_t i = 0; i < n; ++i) all[i][i] = 0;
        for (int edge = 0; edge < 20; ++edge) {
            const auto from = random() % n, to = random() % n;
            const long long cost = random() % 20;
            sample.add_edge(from, to, cost); all[from][to] = std::min(all[from][to], cost);
        }
        for (std::size_t k = 0; k < n; ++k) for (std::size_t i = 0; i < n; ++i) for (std::size_t j = 0; j < n; ++j)
            all[i][j] = std::min(all[i][j], all[i][k] + all[k][j]);
        for (std::size_t i = 0; i < n; ++i) {
            const auto actual = sample.dijkstra(i);
            for (std::size_t j = 0; j < n; ++j) {
                CHECK(actual[j].has_value() == (all[i][j] != infinity));
                if (actual[j]) CHECK(*actual[j] == all[i][j]);
            }
        }
    }
}

void cache() {
    cppds::LRUCache<int, std::string> cache(2);
    cache.put(1, "one"); cache.put(2, "two"); CHECK(*cache.get(1) == "one");
    cache.put(3, "three"); CHECK(cache.peek(2) == nullptr && cache.peek(1));
    cache.put(1, "ONE"); CHECK(*cache.peek(1) == "ONE");
    cache.put(4, "four"); CHECK(cache.peek(3) == nullptr && cache.size() == 2);
    CHECK(cache.erase(1) && !cache.erase(1)); cache.clear(); CHECK(cache.empty());
    cppds::LRUCache<int, int> zero(0); zero.put(1, 1); CHECK(zero.empty() && !zero.get(1));
    cppds::LRUCache<int, int, Collide> actual(5);
    std::deque<std::pair<int, int>> reference; // Front is most recent; intentionally simple model.
    std::mt19937 random(1101);
    for (int step = 0; step < 5000; ++step) {
        const int key = static_cast<int>(random() % 10);
        auto found = std::find_if(reference.begin(), reference.end(), [&](const auto& p) { return p.first == key; });
        if (random() % 2 == 0) {
            actual.put(key, step);
            if (found != reference.end()) reference.erase(found);
            reference.push_front({key, step}); if (reference.size() > 5) reference.pop_back();
        } else {
            const auto* value = actual.get(key);
            CHECK((value != nullptr) == (found != reference.end()));
            if (found != reference.end()) {
                CHECK(*value == found->second);
                const auto entry = *found; reference.erase(found); reference.push_front(entry);
            }
        }
        CHECK(actual.size() == reference.size());
        for (const auto& [k, value] : reference) CHECK(actual.peek(k) && *actual.peek(k) == value);
    }
}
} // namespace

int main() {
    const std::vector<std::pair<const char*, std::function<void()>>> groups{
        {"dynamic array / lifetime / exceptions", dynamic_array}, {"linked list", linked_list},
        {"stack / queue / circular queue", adaptors}, {"binary heap", heap},
        {"BST / AVL", trees}, {"hash map / collisions", hashing}, {"trie", trie},
        {"Fenwick / segment / sparse table", ranges}, {"disjoint set", disjoint_set},
        {"graphs / shortest paths / DAG", graphs}, {"LRU cache", cache}
    };
    int failed = 0;
    for (const auto& [name, test] : groups) {
        try { test(); std::cout << "[PASS] " << name << '\n'; }
        catch (const std::exception& error) { ++failed; std::cerr << "[FAIL] " << name << ": " << error.what() << '\n'; }
    }
    std::cout << checks << " checks, " << groups.size() << " groups, " << failed << " failures\n";
    return failed == 0 ? 0 : 1;
}
