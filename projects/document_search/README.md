# Document search engine

[All projects](../README.md) · [Logic](search_engine.hpp) · [CLI](main.cpp) · [Expected demo output](../../tests/expected/project_document_search.txt)

Build a small inverted index and query documents by words. The custom hash map maps each term to an ordered list of document IDs. A trie checks prefix existence, and a sorted vocabulary produces suggestions.

## Run

From the repository root:

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -I include projects/document_search/main.cpp -o document_search
./document_search
./document_search graphs queues
./document_search --file projects/document_search/sample_documents.txt threads
```

On PowerShell, run `.\document_search.exe` instead. The CMake target is `project_document_search`.

Default output:

```text
Query: data structures
Matches: 2
- Containers
- Graphs
Suggestions for qu: queues
```

## Input and behavior

- Without `--file`, three built-in documents are indexed. With no query arguments, the query is `data structures`.
- A file contains one `title|body` record per nonempty line. The first `|` separates a nonempty title from its body; additional `|` characters belong to the body. Both title and body are indexed.
- Tokenization recognizes ASCII letters and digits, lowercases A–Z, and treats everything else as a separator. `C++20` becomes the tokens `c` and `20`. This is deliberately not a programming-language lexer or Unicode tokenizer.
- Queries use AND semantics: every normalized query term must occur. Repeated terms do not duplicate results. Empty/punctuation-only queries produce no matches.
- Results follow input document order. Suggestions are alphabetical, require one normalized prefix token, and respect a limit; an empty prefix produces no suggestions.
- Invalid file paths/formats print an error and exit with code 1. Zero matches is a successful query, not a process error.

## Design

Index construction deduplicates terms within each document, so each posting list contains each document ID at most once. Because documents are indexed in order, posting lists are already sorted. Query evaluation intersects posting lists rather than scanning every document.

For a query with k terms, lookup is average O(k) hash operations plus the sizes of the posting lists processed by intersection, excluding text processing costs. Vocabulary suggestions use a trie prefix check, binary search, then a scan of returned matches. Memory stores original documents, postings, trie nodes, and a sorted vocabulary: this intentionally spends memory to make lookup easier.

The index is built once and then queried. There is no incremental edit/delete API, ranking, stemming, phrase matching, or disk-backed index. Rebuild after changing the document collection.

## Extend it

Add OR queries, relevance scoring, or incremental document updates. For deletion, choose how to maintain posting order and whether to reclaim trie paths. Test every query result against a straightforward document scan before optimizing.
