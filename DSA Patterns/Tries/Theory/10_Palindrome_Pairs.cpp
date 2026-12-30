/*
 * Palindrome Pairs Using Trie
 * Theory code from the "Tries" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// Insert reversed words into Trie with their index
// For each word, check:
// Case 1: word + reversed_suffix (remaining Trie part is palindrome)
// Case 2: palindrome_prefix + word (word maps to exact reversed word)

struct PalindromeTrie {
    struct TrieNode {
        int children[26];
        int wordIdx;              // index of word ending here (-1 if none)
        vector<int> palindromeIdx;  // indices where suffix from here is palindrome

        TrieNode() : wordIdx(-1) {
            fill(children, children + 26, -1);
        }
    };

    vector<TrieNode> nodes;

    PalindromeTrie() { nodes.emplace_back(); }

    bool isPalin(string& s, int lo, int hi) {
        while (lo < hi)
            if (s[lo++] != s[hi--]) return false;
        return true;
    }

    void insert(string& word, int idx) {
        int curr = 0;
        for (int i = word.size() - 1; i >= 0; i--) {
            // If suffix word[0..i] is palindrome, store idx
            if (isPalin(word, 0, i))
                nodes[curr].palindromeIdx.push_back(idx);

            int c = word[i] - 'a';
            if (nodes[curr].children[c] == -1) {
                nodes[curr].children[c] = nodes.size();
                nodes.emplace_back();
            }
            curr = nodes[curr].children[c];
        }
        nodes[curr].wordIdx = idx;
        nodes[curr].palindromeIdx.push_back(idx);
    }

    void search(string& word, int idx, vector<pair<int,int>>& result) {
        int curr = 0;
        for (int i = 0; i < (int)word.size(); i++) {
            // If a complete reversed word is here and remaining word[i..] is palindrome
            if (nodes[curr].wordIdx != -1 &&
                nodes[curr].wordIdx != idx &&
                isPalin(word, i, word.size() - 1))
                result.push_back({idx, nodes[curr].wordIdx});

            int c = word[i] - 'a';
            if (nodes[curr].children[c] == -1) return;
            curr = nodes[curr].children[c];
        }

        // At end of word — collect all palindrome suffixes
        for (int j : nodes[curr].palindromeIdx)
            if (j != idx)
                result.push_back({idx, j});
    }
};

int main() {
    vector<string> w = {"abcd", "dcba", "lls", "s", "sssll"};
    PalindromeTrie t;
    for (int i = 0; i < 5; i++) t.insert(w[i], i);
    vector<pair<int,int>> r;
    for (int i = 0; i < 5; i++) t.search(w[i], i, r);
    sort(r.begin(), r.end());
    r.erase(unique(r.begin(), r.end()), r.end());
    assert((r == vector<pair<int,int>>{{0, 1}, {1, 0}, {2, 4}, {3, 2}}));
    cout << "Palindrome Pairs Using Trie: all checks passed\n";
    return 0;
}
