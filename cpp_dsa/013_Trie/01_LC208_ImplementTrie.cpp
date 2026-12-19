/*
 * =============================================================================
 *  013_Trie / Problem 01 : Implement Trie (Prefix Tree)
 *  Source : LeetCode 208 (Medium)
 *  Tier   : CODE STRUCTURE PROVIDED - fill in every TODO
 * =============================================================================
 *
 *  DESCRIPTION
 *  A trie (pronounced "try") or prefix tree is a tree data structure used to
 *  efficiently store and retrieve keys in a dataset of strings.
 *
 *  Implement the Trie class:
 *    Trie()                        initialise the trie object
 *    void insert(string word)      insert the string word
 *    bool search(string word)      true if word was inserted before
 *    bool startsWith(string prefix) true if a previously inserted word has
 *                                  the given prefix
 *
 *  EXAMPLE
 *    Trie trie;
 *    trie.insert("apple");
 *    trie.search("apple");     // true
 *    trie.search("app");       // false
 *    trie.startsWith("app");   // true
 *    trie.insert("app");
 *    trie.search("app");       // true
 *
 *  CONSTRAINTS
 *    1 <= word.length, prefix.length <= 2000
 *    word and prefix consist only of lowercase English letters
 *    at most 3 * 10^4 calls in total
 *
 *  TARGET : O(L) per operation, L = length of the word / prefix
 * =============================================================================
 */

#include <array>
#include <iostream>
#include <memory>
#include <string>

class Trie {
public:
    Trie() : root_(std::make_unique<Node>()) {}

    void insert(const std::string& word) {
        // TODO: walk/create children for each char, mark the last node
        (void)word;
    }

    bool search(const std::string& word) const {
        // TODO: find(word) exists AND is the end of a word
        (void)word;
        return false;
    }

    bool startsWith(const std::string& prefix) const {
        // TODO: find(prefix) exists
        (void)prefix;
        return false;
    }

private:
    struct Node {
        std::array<std::unique_ptr<Node>, 26> children;   // 'a' .. 'z'
        bool isWord = false;
    };

    // Node reached by following s from the root, or nullptr.
    const Node* find(const std::string& s) const {
        // TODO
        (void)s;
        return nullptr;
    }

    static int slot(char c) { return c - 'a'; }

    std::unique_ptr<Node> root_;
};

// ----------------------------------------------------------------------------
// Tests - do not edit; make them all print [PASS]
// ----------------------------------------------------------------------------
static void check(bool ok, const std::string& name) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
}

int main() {
    Trie trie;
    trie.insert("apple");
    check(trie.search("apple"), "search inserted word");
    check(!trie.search("app"), "prefix is not a word");
    check(trie.startsWith("app"), "startsWith prefix");
    trie.insert("app");
    check(trie.search("app"), "search after inserting the prefix");
    check(!trie.search("apples") && !trie.startsWith("apz"), "missing words");
    check(trie.startsWith("") , "empty prefix");

    trie.insert("banana");
    check(trie.search("banana") && trie.search("apple"), "independent branches");
    return 0;
}
