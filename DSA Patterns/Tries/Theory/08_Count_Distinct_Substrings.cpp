/*
 * Trie for Counting Distinct Substrings
 * Theory code from the "Tries" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

struct Trie {
    struct TrieNode { TrieNode* children[26] = {}; };
    TrieNode* root = new TrieNode();
    int nodeCount = 1;                   // the root is counted
    void insert(const string& w) {
        TrieNode* cur = root;
        for (char c : w) {
            if (!cur->children[c - 'a']) { cur->children[c - 'a'] = new TrieNode(); nodeCount++; }
            cur = cur->children[c - 'a'];
        }
    }
};

// Build suffix trie and count distinct substrings
// Naive approach — O(n^2) space and time
int countDistinctSubstrings(string s) {
    Trie trie;
    int n = s.size();

    // Insert every suffix
    for (int i = 0; i < n; i++)
        trie.insert(s.substr(i));

    // Count total nodes created (each node = one distinct non-empty prefix = one distinct substring)
    // Implementation: track node creation count in Trie
    return trie.nodeCount - 1;  // subtract root
}

int main() {
    assert(countDistinctSubstrings("abab") == 7);   // a b ab ba aba bab abab
    cout << "Trie for Counting Distinct Substrings: all checks passed\n";
    return 0;
}
