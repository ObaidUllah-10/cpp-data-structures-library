#pragma once
#include <cppds/hash_map.hpp>
#include <cppds/trie.hpp>
#include <algorithm>
#include <cstddef>
#include <iterator>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace sample::search {
struct Document { std::string title, body; };

// ASCII tokenization: punctuation separates words; A-Z becomes a-z.
inline std::vector<std::string> tokenize(std::string_view text) {
    std::vector<std::string> words;
    std::string current;
    for (unsigned char ch : text) {
        if (ch >= 'A' && ch <= 'Z') ch = static_cast<unsigned char>(ch - 'A' + 'a');
        if ((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9')) current += static_cast<char>(ch);
        else if (!current.empty()) { words.push_back(std::move(current)); current.clear(); }
    }
    if (!current.empty()) words.push_back(std::move(current));
    return words;
}

class SearchEngine {
    std::vector<Document> documents_;
    cppds::HashMap<std::string, std::vector<std::size_t>> postings_;
    cppds::Trie prefixes_;
    std::vector<std::string> vocabulary_;
public:
    explicit SearchEngine(std::vector<Document> documents) : documents_(std::move(documents)) {
        std::set<std::string> vocabulary;
        for (std::size_t id = 0; id < documents_.size(); ++id) {
            auto words = tokenize(documents_[id].title + " " + documents_[id].body);
            std::sort(words.begin(), words.end());
            words.erase(std::unique(words.begin(), words.end()), words.end());
            for (const auto& word : words) {
                if (auto* ids = postings_.find(word)) ids->push_back(id);
                else postings_.insert_or_assign(word, {id});
                prefixes_.insert(word);
                vocabulary.insert(word);
            }
        }
        vocabulary_.assign(vocabulary.begin(), vocabulary.end());
    }
    std::size_t size() const noexcept { return documents_.size(); }
    const Document& document(std::size_t id) const { return documents_.at(id); }
    std::vector<std::size_t> search(std::string_view query) const {
        const auto words = tokenize(query);
        if (words.empty()) return {};
        const auto* first = postings_.find(words.front());
        if (!first) return {};
        auto result = *first;
        for (std::size_t i = 1; i < words.size() && !result.empty(); ++i) {
            const auto* next = postings_.find(words[i]);
            if (!next) return {};
            std::vector<std::size_t> common;
            std::set_intersection(result.begin(), result.end(), next->begin(), next->end(), std::back_inserter(common));
            result.swap(common);
        }
        return result; // AND search; IDs are stable insertion order, not relevance scores.
    }
    std::vector<std::string> suggest(std::string_view prefix, std::size_t limit = 5) const {
        const auto words = tokenize(prefix);
        if (limit == 0 || words.size() != 1 || !prefixes_.starts_with(words.front())) return {};
        std::vector<std::string> result;
        auto it = std::lower_bound(vocabulary_.begin(), vocabulary_.end(), words.front());
        while (it != vocabulary_.end() && result.size() < limit && it->compare(0, words.front().size(), words.front()) == 0)
            result.push_back(*it++);
        return result;
    }
};
} // namespace sample::search
