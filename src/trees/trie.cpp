// trie.cpp  -  Trie (prefix tree): a tree keyed by the characters of strings.
//
// A trie stores a set of strings by their shared prefixes. Each edge is labeled
// with a character, so every path from the root spells out a prefix, and a flag
// marks which nodes complete a real word. Words that share a prefix share the
// same path until they diverge, which makes prefix queries ("does any stored
// word start with 'app'?") trivial and fast.
//
// This is the structure behind autocomplete, spell-checkers, and IP routing
// tables. Here the alphabet is the 26 lowercase letters, so each node has up to
// 26 children stored in a fixed array.
//
// Complexity (L = length of the word or prefix):
//   insert / search / starts_with : O(L), independent of how many words are
//   stored. That is the trie's headline feature: lookups do not slow down as the
//   dictionary grows.
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/trees/trie src/trees/trie.cpp

#include <iostream>
#include <format>
#include <memory>
#include <array>
#include <string>
#include <string_view>

struct TrieNode {
    std::array<std::unique_ptr<TrieNode>, 26> child{};
    bool is_word = false; // true if a stored word ends exactly here
};

class Trie {
public:
    Trie() : root(std::make_unique<TrieNode>()) {}

    void insert(std::string_view word) {
        TrieNode* cur = root.get();
        for (char c : word) {
            int i = c - 'a';
            if (!cur->child[i]) cur->child[i] = std::make_unique<TrieNode>();
            cur = cur->child[i].get();
        }
        cur->is_word = true;
    }

    // Is this exact word stored?
    bool search(std::string_view word) const {
        const TrieNode* node = find(word);
        return node && node->is_word;
    }

    // Does any stored word start with this prefix?
    bool starts_with(std::string_view prefix) const {
        return find(prefix) != nullptr;
    }

private:
    std::unique_ptr<TrieNode> root;

    // Walk the path spelled by s; return the node it ends at, or null if the
    // path runs off the tree.
    const TrieNode* find(std::string_view s) const {
        const TrieNode* cur = root.get();
        for (char c : s) {
            int i = c - 'a';
            if (!cur->child[i]) return nullptr;
            cur = cur->child[i].get();
        }
        return cur;
    }
};

int main() {
    Trie trie;
    for (std::string_view w : {"apple", "app", "apply", "banana", "band"})
        trie.insert(w);
    std::cout << "Inserted: apple, app, apply, banana, band\n\n";

    std::cout << std::format("search(\"app\")     = {} (a stored word)\n", trie.search("app"));
    std::cout << std::format("search(\"appl\")    = {} (a prefix, not a word)\n", trie.search("appl"));
    std::cout << std::format("search(\"apple\")   = {}\n", trie.search("apple"));
    std::cout << std::format("starts_with(\"app\")= {}\n", trie.starts_with("app"));
    std::cout << std::format("starts_with(\"ban\")= {}\n", trie.starts_with("ban"));
    std::cout << std::format("starts_with(\"cat\")= {}\n", trie.starts_with("cat"));
}
