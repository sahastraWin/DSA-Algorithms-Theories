/*
 * Classic Problems and Pattern Recognition
 * Theory code from the "Tries" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

struct Trie {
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

    TrieNode* root;

    Trie() { root = new TrieNode(); }

    // ─────────────────────────────────────────────
    // INSERT a word — O(L)
    // ─────────────────────────────────────────────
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

    // ─────────────────────────────────────────────
    // SEARCH for exact word — O(L)
    // ─────────────────────────────────────────────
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

    // ─────────────────────────────────────────────
    // STARTS WITH prefix check — O(L)
    // ─────────────────────────────────────────────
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

    // ─────────────────────────────────────────────
    // COUNT words with given prefix — O(L)
    // ─────────────────────────────────────────────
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

    // ─────────────────────────────────────────────
    // COUNT exact occurrences of word — O(L)
    // ─────────────────────────────────────────────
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
};
using TrieNode = Trie::TrieNode;

string replaceWords(vector<string>& dictionary, string sentence) {
    Trie trie;
    for (string& root : dictionary)
        trie.insert(root);

    istringstream iss(sentence);
    string word, result = "";

    while (iss >> word) {
        if (!result.empty()) result += " ";

        // Find shortest root that is a prefix of word
        TrieNode* curr = trie.root;
        string replacement = word;

        for (int i = 0; i < (int)word.size(); i++) {
            int idx = word[i] - 'a';
            if (!curr->children[idx]) break;
            curr = curr->children[idx];
            if (curr->isEnd) {
                replacement = word.substr(0, i + 1);
                break;
            }
        }

        result += replacement;
    }

    return result;
}
// dictionary = ["cat","bat","rat"], sentence = "the cattle was rattled by the battery"
// → "the cat was rat by the bat"

int main() {
    vector<string> d = {"cat", "bat", "rat"};
    assert(replaceWords(d, "the cattle was rattled by the battery") == "the cat was rat by the bat");
    cout << "Classic Problems and Pattern Recognition: all checks passed\n";
    return 0;
}
