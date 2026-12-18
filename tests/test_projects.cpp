#include "test_support.hpp"
#include "../projects/document_search/search_engine.hpp"
#include "../projects/route_planner/route_planner.hpp"
#include "../projects/sales_analytics/sales_ledger.hpp"
#include <algorithm>
#include <iostream>
#include <limits>
#include <numeric>
#include <random>
#include <string>
#include <vector>

using cppds_test::expect_throw;

void search_tests() {
    using namespace sample::search;
    CHECK(tokenize("C++20, QUEUES! a-b") == std::vector<std::string>({"c", "20", "queues", "a", "b"}));
    const SearchEngine engine({{"One", "Trees trees graphs."}, {"Two", "Graphs queues"}, {"Empty", ""}});
    CHECK(engine.search("TREES graphs") == std::vector<std::size_t>({0}));
    CHECK(engine.search("graphs graphs") == std::vector<std::size_t>({0, 1}));
    CHECK(engine.search("missing").empty());
    CHECK(engine.search("?!").empty());
    CHECK(engine.search("empty") == std::vector<std::size_t>({2})); // Titles are indexed too.
    CHECK(engine.suggest("tr") == std::vector<std::string>({"trees"}));
    CHECK(engine.suggest("t", 1) == std::vector<std::string>({"trees"}));
    CHECK(engine.suggest("two words").empty());
    CHECK(engine.suggest("").empty());
    CHECK(engine.suggest("t", 0).empty());
    expect_throw<std::out_of_range>([&] { engine.document(3); });
    const SearchEngine empty({}); CHECK(empty.size() == 0 && empty.search("anything").empty());

    // Compare postings intersections with a scan over independently generated token sets.
    std::mt19937 random(123);
    std::vector<Document> documents;
    std::vector<std::set<std::string>> model;
    for (int id = 0; id < 80; ++id) {
        std::string body;
        std::set<std::string> words;
        for (int term = 0; term < 8; ++term) {
            const auto word = "word" + std::to_string(random() % 20);
            body += word + ' '; words.insert(word);
        }
        documents.push_back({"doc", body}); model.push_back(std::move(words));
    }
    const SearchEngine generated(std::move(documents));
    for (int query = 0; query < 100; ++query) {
        const auto a = "word" + std::to_string(random() % 25), b = "word" + std::to_string(random() % 25);
        std::vector<std::size_t> expected;
        for (std::size_t id = 0; id < model.size(); ++id) if (model[id].count(a) && model[id].count(b)) expected.push_back(id);
        CHECK(generated.search(a + " " + b) == expected);
    }
}

void route_tests() {
    using sample::routes::RoutePlanner;
    RoutePlanner planner({"A", "B", "C", "D"});
    planner.add_road("A", "B", 9); planner.add_road("A", "C", 1); planner.add_road("C", "B", 2);
    const auto route = planner.cheapest_route("A", "B");
    CHECK(route && route->cost == 3 && route->stops == std::vector<std::string>({"A", "C", "B"}));
    CHECK(!planner.cheapest_route("A", "D"));
    CHECK(planner.cheapest_route("A", "A")->stops == std::vector<std::string>({"A"}));
    expect_throw<std::out_of_range>([&] { planner.cheapest_route("unknown", "B"); });
    expect_throw<std::invalid_argument>([&] { planner.add_road("A", "B", -1); });
    expect_throw<std::invalid_argument>([] { RoutePlanner duplicate({"A", "A"}); });
    planner.add_road("A", "C", 0); planner.add_road("C", "B", 0);
    CHECK(planner.cheapest_route("B", "A")->cost == 0);
    RoutePlanner huge({"A", "B", "C"});
    huge.add_road("A", "B", std::numeric_limits<long long>::max());
    huge.add_road("B", "C", 1);
    expect_throw<std::overflow_error>([&] { huge.cheapest_route("A", "C"); });

    std::mt19937 random(456);
    for (int trial = 0; trial < 20; ++trial) {
        std::vector<std::string> names;
        for (int i = 0; i < 7; ++i) names.push_back(std::to_string(i));
        RoutePlanner actual(names);
        constexpr long long infinity = 1000000;
        std::vector<std::vector<long long>> weights(7, std::vector<long long>(7, infinity));
        for (std::size_t i = 0; i < 7; ++i) weights[i][i] = 0;
        for (int edge = 0; edge < 15; ++edge) {
            const auto a = random() % 7, b = random() % 7;
            const long long cost = random() % 20;
            actual.add_road(names[a], names[b], cost);
            weights[a][b] = weights[b][a] = std::min(weights[a][b], cost);
        }
        auto distances = weights;
        for (std::size_t k = 0; k < 7; ++k) for (std::size_t i = 0; i < 7; ++i) for (std::size_t j = 0; j < 7; ++j)
            distances[i][j] = std::min(distances[i][j], distances[i][k] + distances[k][j]);
        for (std::size_t i = 0; i < 7; ++i) for (std::size_t j = 0; j < 7; ++j) {
            const auto found = actual.cheapest_route(names[i], names[j]);
            CHECK(found.has_value() == (distances[i][j] != infinity));
            if (!found) continue;
            CHECK(found->cost == distances[i][j]);
            CHECK(found->stops.front() == names[i] && found->stops.back() == names[j]);
            long long total = 0;
            for (std::size_t s = 1; s < found->stops.size(); ++s)
                total += weights[static_cast<std::size_t>(std::stoi(found->stops[s - 1]))][static_cast<std::size_t>(std::stoi(found->stops[s]))];
            CHECK(total == found->cost);
        }
    }
}

void sales_tests() {
    using sample::sales::SalesLedger;
    SalesLedger empty({}); CHECK(empty.total(0, 0) == 0 && empty.peak(0, 0) == 0);
    expect_throw<std::invalid_argument>([] { SalesLedger bad({1, -1}); });
    expect_throw<std::overflow_error>([] { SalesLedger bad({std::numeric_limits<long long>::max(), 1}); });
    SalesLedger edge({std::numeric_limits<long long>::max(), 0});
    expect_throw<std::overflow_error>([&] { edge.correct(1, 1); });
    CHECK(edge.total(0, 2) == std::numeric_limits<long long>::max());
    edge.correct(0, 0); CHECK(edge.total(0, 2) == 0);
    std::vector<long long> model(32, 0);
    SalesLedger ledger(model);
    std::mt19937 random(789);
    for (int step = 0; step < 2000; ++step) {
        const auto index = random() % model.size();
        const long long value = random() % 10000;
        ledger.correct(index, value); model[index] = value;
        const auto left = random() % (model.size() + 1), right = left + random() % (model.size() - left + 1);
        CHECK(ledger.total(left, right) == std::accumulate(model.begin() + left, model.begin() + right, 0LL));
        CHECK(ledger.peak(left, right) == (left == right ? 0 : *std::max_element(model.begin() + left, model.begin() + right)));
    }
    expect_throw<std::invalid_argument>([&] { ledger.correct(0, -1); });
    expect_throw<std::out_of_range>([&] { ledger.correct(32, 0); });
    expect_throw<std::out_of_range>([&] { ledger.total(2, 1); });
}

int main() {
    try {
        search_tests(); route_tests(); sales_tests();
        std::cout << "Project tests: " << cppds_test::checks << " checks passed\n";
    } catch (const std::exception& error) { std::cerr << error.what() << '\n'; return 1; }
}
