/*
 * Compressed Trie (Patricia Trie / Radix Tree)
 * Theory code from the "Tries" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

struct CompressedTrieNode {
    unordered_map<char, CompressedTrieNode*> children;
    string label;     // the edge label (substring)
    bool isEnd = false;

    CompressedTrieNode(string lbl = "") : label(lbl) {}
};

int main() {
    CompressedTrieNode root;
    root.children['a'] = new CompressedTrieNode("app");
    root.children['a']->isEnd = true;
    assert(root.children['a']->label == "app");
    cout << "full insert/search: see DSA Patterns/Tries/Exercises/05_*.cpp\n";
    cout << "Compressed Trie (Patricia Trie / Radix Tree): all checks passed\n";
    return 0;
}
