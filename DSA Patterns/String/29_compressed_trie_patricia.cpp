/*
 * QUESTION:
 * Compressed Trie (Patricia Trie / Radix Tree)
 * Space-optimized trie that merges chains of single-child nodes into
 * single edges labeled with substrings (instead of individual characters).
 * Input: Set of words, queries (search, startsWith)
 * Output: Answers to queries
 *
 * INTUITION:
 * Problem with standard trie: if many words share a long unique suffix,
 * we create a long chain of single-child nodes — wasteful.
 * Example: inserting "abcdef" and "abcxyz" creates 6 nodes for the common prefix "abc"
 * plus 3+3 nodes for "def" and "xyz" = 12 nodes total.
 * In a Patricia trie, "abc" is stored as a single edge label → only 3 nodes.
 *
 * Patricia Trie properties:
 * - Each edge is labeled with a non-empty string (substring).
 * - Every internal node has ≥ 2 children.
 * - Number of leaves = number of inserted strings.
 * - Number of internal nodes < number of leaves.
 * - Total nodes ≤ 2n - 1 where n = number of strings.
 *
 * On insert: find the longest common prefix with the existing edge label.
 * If partial match → split the edge and create an internal node.
 * On search: consume the edge label character by character at each node.
 *
 * Used in: IP routing tables, dictionary compression, suffix trees.
 *
 * TC: O(L) per insert/search, L = string length
 * SC: O(n * L) — stores edge labels as strings
 */

#include <bits/stdc++.h>
using namespace std;

struct PatriciaNode {
    map<char, pair<string, PatriciaNode*>> children; // first char → (edge_label, child)
    bool isEnd = false;
};

struct PatriciaTrie {
    PatriciaNode *root = new PatriciaNode();

    void insert(const string &word) {
        PatriciaNode *cur = root;
        int i = 0;
        while (i < (int)word.size()) {
            char c = word[i];
            if (!cur->children.count(c)) {
                cur->children[c] = {word.substr(i), new PatriciaNode()};
                cur->children[c].second->isEnd = true;
                return;
            }
            auto &[label, nxt] = cur->children[c];
            int j = 0;
            while (j < (int)label.size() && i < (int)word.size() && label[j] == word[i])
                j++, i++;
            if (j == (int)label.size()) { cur = nxt; continue; }
            // split: create internal node
            PatriciaNode *split = new PatriciaNode();
            split->children[label[j]] = {label.substr(j), nxt};
            label = label.substr(0, j);
            cur->children[c].second = split;
            if (i == (int)word.size()) { split->isEnd = true; return; }
            split->children[word[i]] = {word.substr(i), new PatriciaNode()};
            split->children[word[i]].second->isEnd = true;
            return;
        }
        cur->isEnd = true;
    }

    bool search(const string &word) {
        PatriciaNode *cur = root;
        int i = 0;
        while (i < (int)word.size()) {
            char c = word[i];
            if (!cur->children.count(c)) return false;
            auto &[label, nxt] = cur->children[c];
            for (int j = 0; j < (int)label.size(); j++, i++) {
                if (i >= (int)word.size() || label[j] != word[i]) return false;
            }
            cur = nxt;
        }
        return cur->isEnd;
    }
};

int main() {
    PatriciaTrie pt;
    pt.insert("apple"); pt.insert("app"); pt.insert("application");
    cout << pt.search("apple")       << "\n"; // 1
    cout << pt.search("app")         << "\n"; // 1
    cout << pt.search("appl")        << "\n"; // 0
    cout << pt.search("application") << "\n"; // 1
    return 0;
}
