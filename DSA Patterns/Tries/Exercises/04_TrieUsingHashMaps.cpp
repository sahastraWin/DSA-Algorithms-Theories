/*
 * QUESTION:
 * Implement a Trie using Hash Maps (unordered_map) instead of fixed-size arrays,
 * to support large or arbitrary character sets (e.g., Unicode, digits, symbols).
 *
 * Support:
 *   - insert(word)
 *   - search(word)       -> exact match
 *   - startsWith(prefix) -> prefix match
 *
 * Characters can be any character (not just a-z).
 *
 * Example:
 *   Insert: "cat", "car", "cart", "care", "dog"
 *   search("car")     -> true
 *   search("cart")    -> true
 *   search("care")    -> true
 *   search("ca")      -> false
 *   startsWith("ca")  -> true
 *   startsWith("do")  -> true
 *   startsWith("don") -> false
 *
 * TIME COMPLEXITY:
 *   Insert / Search / StartsWith : O(L) average  where L = word/prefix length
 *   Character transition         : O(1) average  (hash map lookup)
 *
 * SPACE COMPLEXITY:
 *   O(N * L) where N = number of words, L = average word length
 *   Only stores characters that actually exist (sparse), saving memory
 *   compared to the 26-child array approach for large alphabets.
 *
 * INTUITION (How to think about this):
 *   - The problem with the fixed-size array (children[26]) approach is that
 *     for large character sets (Unicode has 100k+ characters), allocating
 *     an array of that size per node is wasteful.
 *   - With a hash map, each node only stores the children that actually exist.
 *   - Trade-off: hash map has O(1) average but not O(1) worst case like arrays,
 *     and has higher constant factor overhead (memory & time per lookup).
 *   - Use this when: alphabet is large, words are sparse, memory is a concern.
 *   - Use array-based trie when: alphabet is small (a-z), speed is critical.
 */

#include <bits/stdc++.h>
using namespace std;

struct TrieNode {
    unordered_map<char, TrieNode*> children;
    bool isEnd;

    TrieNode() : isEnd(false) {}
};

class Trie {
public:
    TrieNode* root;

    Trie() {
        root = new TrieNode();
    }

    void insert(const string& word) {
        TrieNode* node = root;
        for (int i = 0; i < (int)word.size(); i++) {
            char c = word[i];
            if (node->children.find(c) == node->children.end()) {
                node->children[c] = new TrieNode();
            }
            node = node->children[c];
        }
        node->isEnd = true;
    }

    bool search(const string& word) {
        TrieNode* node = root;
        for (int i = 0; i < (int)word.size(); i++) {
            char c = word[i];
            if (node->children.find(c) == node->children.end()) return false;
            node = node->children[c];
        }
        return node->isEnd;
    }

    bool startsWith(const string& prefix) {
        TrieNode* node = root;
        for (int i = 0; i < (int)prefix.size(); i++) {
            char c = prefix[i];
            if (node->children.find(c) == node->children.end()) return false;
            node = node->children[c];
        }
        return true;
    }

    // Clean up memory
    void freeTrie(TrieNode* node) {
        for (auto& p : node->children) {
            freeTrie(p.second);
        }
        delete node;
    }

    ~Trie() {
        freeTrie(root);
    }
};

int main() {
    Trie trie;

    trie.insert("cat");
    trie.insert("car");
    trie.insert("cart");
    trie.insert("care");
    trie.insert("dog");

    cout << "search(\"car\")     : " << (trie.search("car")     ? "true" : "false") << "\n"; // true
    cout << "search(\"cart\")    : " << (trie.search("cart")    ? "true" : "false") << "\n"; // true
    cout << "search(\"care\")    : " << (trie.search("care")    ? "true" : "false") << "\n"; // true
    cout << "search(\"ca\")      : " << (trie.search("ca")      ? "true" : "false") << "\n"; // false
    cout << "startsWith(\"ca\")  : " << (trie.startsWith("ca")  ? "true" : "false") << "\n"; // true
    cout << "startsWith(\"do\")  : " << (trie.startsWith("do")  ? "true" : "false") << "\n"; // true
    cout << "startsWith(\"don\") : " << (trie.startsWith("don") ? "true" : "false") << "\n"; // false

    // Works with any characters
    Trie trie2;
    trie2.insert("hello world");
    trie2.insert("123abc");
    trie2.insert("abc@xyz");
    cout << "\nsearch(\"hello world\") : " << (trie2.search("hello world") ? "true" : "false") << "\n";
    cout << "search(\"123abc\")      : " << (trie2.search("123abc")      ? "true" : "false") << "\n";
    cout << "startsWith(\"abc@\")    : " << (trie2.startsWith("abc@")    ? "true" : "false") << "\n";

    return 0;
}
