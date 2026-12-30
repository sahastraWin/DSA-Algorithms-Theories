/*
 * Trie Deletion - The Tricky Operation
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

// Returns true if the node can be deleted (no children, no other words)
// Returns true when curr is no longer used by any word and can be freed.
// Every node on the path loses one word, so its prefixCount goes down by one.
bool deleteWord(TrieNode* curr, string& word, int depth) {
    if (depth > 0) curr->prefixCount--;      // the root keeps no counter

    if (depth == (int)word.size()) {
        curr->wordCount--;                   // remove one copy of the word
        if (curr->wordCount == 0) curr->isEnd = false;
    } else {
        int idx = word[depth] - 'a';
        if (deleteWord(curr->children[idx], word, depth + 1)) {
            delete curr->children[idx];
            curr->children[idx] = nullptr;
        }
    }

    return depth > 0 && curr->prefixCount == 0;   // no word passes through here
}

void remove(string word) {
    if (!search(word)) return;    // missing word: counters must not change
    deleteWord(root, word, 0);
}

int main() {
    insert("apple"); insert("app");
    remove(string("apple"));   // string(...) avoids the C library remove(const char*)
    assert(!search("apple") && search("app"));
    remove(string("banana"));    // not present: nothing may change
    assert(search("app") && root->children[0]->prefixCount == 1);
    remove(string("app"));
    assert(!search("app") && root->children[0] == nullptr);
    cout << "Trie Deletion: all checks passed\n";
    return 0;
}
