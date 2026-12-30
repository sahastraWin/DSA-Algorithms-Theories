/*
 * QUESTION:
 * Implement a Standard Trie data structure that supports three operations:
 * 1. Insert a word into the trie.
 * 2. Search if a word exists in the trie.
 * 3. Delete a word from the trie.
 *
 * Each edge in the trie represents a single character.
 * All words consist of lowercase English letters ('a' to 'z').
 *
 * Example:
 *   Insert: "apple", "app"
 *   Search("apple")  -> true
 *   Search("app")    -> true
 *   Search("ap")     -> false
 *   Delete("apple")
 *   Search("apple")  -> false
 *   Search("app")    -> true  (still present)
 *
 * TIME COMPLEXITY:
 *   Insert  : O(L)  where L = length of the word
 *   Search  : O(L)
 *   Delete  : O(L)
 *
 * SPACE COMPLEXITY:
 *   O(N * 26) where N = total number of characters inserted across all words
 *
 * INTUITION (How to think about this):
 *   - Imagine a tree where the ROOT is empty.
 *   - Each NODE has up to 26 children (one per letter a-z).
 *   - To INSERT "apple", walk from root: create/follow node for 'a',
 *     then 'p', then 'p', then 'l', then 'e', and mark the last node
 *     as end-of-word (isEnd = true).
 *   - To SEARCH "apple", walk the same path. If at any point the child
 *     doesn't exist, return false. After consuming all characters,
 *     check if isEnd == true.
 *   - To DELETE "apple", first check it exists, then walk the path and
 *     unmark isEnd. Then clean up nodes that are no longer needed
 *     (nodes that have no children and are not end of another word).
 *     This is done recursively from the end back to the root.
 */

#include <bits/stdc++.h>
using namespace std;

struct TrieNode {
    TrieNode* children[26];
    bool isEnd;

    TrieNode() {
        for (int i = 0; i < 26; i++) children[i] = nullptr;
        isEnd = false;
    }
};

class Trie {
public:
    TrieNode* root;

    Trie() {
        root = new TrieNode();
    }

    // Insert a word into the trie (0-based character indexing via 'a')
    void insert(const string& word) {
        TrieNode* node = root;
        for (int i = 0; i < (int)word.size(); i++) {
            int idx = word[i] - 'a';
            if (node->children[idx] == nullptr) {
                node->children[idx] = new TrieNode();
            }
            node = node->children[idx];
        }
        node->isEnd = true;
    }

    // Search if exact word exists in trie
    bool search(const string& word) {
        TrieNode* node = root;
        for (int i = 0; i < (int)word.size(); i++) {
            int idx = word[i] - 'a';
            if (node->children[idx] == nullptr) return false;
            node = node->children[idx];
        }
        return node->isEnd;
    }

    // Check if any word with given prefix exists
    bool startsWith(const string& prefix) {
        TrieNode* node = root;
        for (int i = 0; i < (int)prefix.size(); i++) {
            int idx = prefix[i] - 'a';
            if (node->children[idx] == nullptr) return false;
            node = node->children[idx];
        }
        return true;
    }

    // Helper: check if a node has no children
    bool isEmpty(TrieNode* node) {
        for (int i = 0; i < 26; i++) {
            if (node->children[i] != nullptr) return false;
        }
        return true;
    }

    // Recursive delete helper
    // Returns true if the current node should be deleted
    bool deleteHelper(TrieNode* node, const string& word, int depth) {
        if (node == nullptr) return false;

        if (depth == (int)word.size()) {
            // Word ends here; unmark end
            if (node->isEnd) node->isEnd = false;
            // Delete this node only if it has no children
            return isEmpty(node);
        }

        int idx = word[depth] - 'a';
        bool shouldDeleteChild = deleteHelper(node->children[idx], word, depth + 1);

        if (shouldDeleteChild) {
            delete node->children[idx];
            node->children[idx] = nullptr;
            // Delete current node if it's not end of another word and has no children
            return (!node->isEnd && isEmpty(node));
        }
        return false;
    }

    void deleteWord(const string& word) {
        if (!search(word)) return; // Word not present
        deleteHelper(root, word, 0);
    }
};

int main() {
    Trie trie;

    trie.insert("apple");
    trie.insert("app");
    trie.insert("apt");
    trie.insert("bat");

    cout << "Search 'apple': "  << (trie.search("apple")  ? "true" : "false") << "\n"; // true
    cout << "Search 'app': "    << (trie.search("app")    ? "true" : "false") << "\n"; // true
    cout << "Search 'ap': "     << (trie.search("ap")     ? "true" : "false") << "\n"; // false
    cout << "Prefix 'ap': "     << (trie.startsWith("ap") ? "true" : "false") << "\n"; // true

    trie.deleteWord("apple");
    cout << "\nAfter deleting 'apple':\n";
    cout << "Search 'apple': "  << (trie.search("apple")  ? "true" : "false") << "\n"; // false
    cout << "Search 'app': "    << (trie.search("app")    ? "true" : "false") << "\n"; // true

    return 0;
}
