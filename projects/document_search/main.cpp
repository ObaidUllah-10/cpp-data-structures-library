#include "search_engine.hpp"
#include <fstream>
#include <iostream>
#include <stdexcept>

int main(int argc, char** argv) {
    try {
        std::vector<sample::search::Document> documents{
            {"Containers", "C++ data structures include vectors and queues."},
            {"Graphs", "Graph algorithms use queues and data structures."},
            {"Concurrency", "C++20 threads coordinate parallel jobs."}
        };
        int first_query = 1;
        if (argc > 1 && std::string(argv[1]) == "--file") {
            if (argc < 3) throw std::invalid_argument("usage: document_search [--file path] [query words...]");
            std::ifstream input(argv[2]);
            if (!input) throw std::runtime_error("cannot open input file");
            documents.clear();
            std::string line;
            while (std::getline(input, line)) {
                if (line.empty()) continue;
                const auto separator = line.find('|');
                if (separator == std::string::npos || separator == 0)
                    throw std::invalid_argument("each nonempty line must contain title|body");
                documents.push_back({line.substr(0, separator), line.substr(separator + 1)});
            }
            if (input.bad()) throw std::runtime_error("failed to read input file");
            first_query = 3;
        }
        std::string query;
        for (int i = first_query; i < argc; ++i) { if (!query.empty()) query += ' '; query += argv[i]; }
        if (query.empty()) query = "data structures";
        const sample::search::SearchEngine engine(std::move(documents));
        const auto matches = engine.search(query);
        std::cout << "Query: " << query << "\nMatches: " << matches.size() << '\n';
        for (auto id : matches) std::cout << "- " << engine.document(id).title << '\n';
        std::cout << "Suggestions for qu:";
        for (const auto& word : engine.suggest("qu")) std::cout << ' ' << word;
        std::cout << '\n';
    } catch (const std::exception& error) { std::cerr << "Error: " << error.what() << '\n'; return 1; }
}
