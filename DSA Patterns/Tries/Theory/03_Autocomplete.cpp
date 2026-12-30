/*
 * Autocomplete - Collecting All Words with a Prefix
 * Theory code from the "Tries" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// ---------- trie core (section 4 of the notes) ----------
struct TrieNode {
    TrieNode* children[26];
    bool isEnd;
    int prefixCount;   // words passing through (including this node)
    int wordCount;     // words ending exactly here

    TrieNode() : isEnd(false), prefixCount(0), wordCount(0) {
        for (int i = 0; i < 26; i++)
            children[i] = nullptr;
    }
};

TrieNode* root = new TrieNode();


// INSERT a word — O(L)
void insert(string word) {
    TrieNode* curr = root;

    for (char c : word) {
        int idx = c - 'a';
        if (!curr->children[idx])
            curr->children[idx] = new TrieNode();
        curr = curr->children[idx];
        curr->prefixCount++;     // increment for every node on path
    }

    curr->isEnd = true;
    curr->wordCount++;           // increment at terminal node
}

// SEARCH for exact word — O(L)
bool search(string word) {
    TrieNode* curr = root;

    for (char c : word) {
        int idx = c - 'a';
        if (!curr->children[idx])
            return false;        // prefix path broken
        curr = curr->children[idx];
    }

    return curr->isEnd;          // path exists AND it's a complete word
}

// STARTS WITH prefix check — O(L)
bool startsWith(string prefix) {
    TrieNode* curr = root;

    for (char c : prefix) {
        int idx = c - 'a';
        if (!curr->children[idx])
            return false;
        curr = curr->children[idx];
    }

    return true;                 // path exists (don't care if word ends here)
}

// COUNT words with given prefix — O(L)
int countPrefix(string prefix) {
    TrieNode* curr = root;

    for (char c : prefix) {
        int idx = c - 'a';
        if (!curr->children[idx])
            return 0;
        curr = curr->children[idx];
    }

    return curr->prefixCount;    // stored count — O(1) after traversal
}

// COUNT exact occurrences of word — O(L)
int countWord(string word) {
    TrieNode* curr = root;

    for (char c : word) {
        int idx = c - 'a';
        if (!curr->children[idx])
            return 0;
        curr = curr->children[idx];
    }

    return curr->wordCount;
}

// ---------- this section ----------

// Collect all words starting from a given node
void collectWords(TrieNode* node, string current, vector<string>& result) {
    if (!node) return;

    if (node->isEnd)
        result.push_back(current);   // found a complete word

    for (int i = 0; i < 26; i++) {
        if (node->children[i]) {
            collectWords(
                node->children[i],
                current + (char)('a' + i),
                result
            );
        }
    }
}

// Return all words with given prefix
vector<string> autocomplete(string prefix) {
    TrieNode* curr = root;

    for (char c : prefix) {
        int idx = c - 'a';
        if (!curr->children[idx])
            return {};           // prefix doesn't exist
        curr = curr->children[idx];
    }

    vector<string> result;
    collectWords(curr, prefix, result);
    return result;
}

// autocomplete("ap") with {"apple", "app", "apt"} inserted
// → ["app", "apple", "apt"]  (in lexicographic order)

int main() {
    for (string w : {"car", "card", "care", "cat", "dog"}) insert(w);
    assert((autocomplete("car") == vector<string>{"car", "card", "care"}));
    assert(autocomplete("x").empty());
    cout << "Autocomplete: all checks passed\n";
    return 0;
}
