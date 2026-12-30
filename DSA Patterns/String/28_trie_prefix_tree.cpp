/*
 * QUESTION:
 * Trie (Prefix Tree)
 * A tree data structure for O(L) insert and search where L = string length.
 * Ideal for prefix queries and autocomplete.
 * Input: A set of words, then queries (search, startsWith)
 * Output: Answers to search and prefix queries
 *
 * INTUITION:
 * A trie stores strings by their characters along root-to-node paths.
 * Each node has up to 26 children (one per letter).
 * A node marked isEnd = true means a complete word ends there.
 *
 * Insert word: walk from root, create nodes for missing characters.
 * Search word: walk from root following characters. If any missing → false.
 *              If fully traversed → check isEnd.
 * StartsWith(prefix): walk from root. If any missing → false. Else true.
 *
 * Why not use a hash map? Trie gives O(L) operations AND supports:
 *   - All words with a given prefix (subtree traversal)
 *   - Lexicographic ordering (DFS gives sorted words)
 *   - Longest prefix queries
 *   - XOR-based operations (on binary tries)
 *
 * Space: O(ALPHA * total_characters_inserted) — one node per char in worst case.
 *
 * TC: O(L) per insert/search/startsWith where L = word length
 * SC: O(ALPHA * N * L) worst case — N words each of length L, all distinct chars
 */

#include <bits/stdc++.h>
using namespace std;

const int ALPHA = 26;

struct Trie {
    struct Node {
        int children[ALPHA];
        bool isEnd;
        Node() : isEnd(false) { fill(children, children+ALPHA, -1); }
    };
    vector<Node> nodes;

    Trie() { nodes.emplace_back(); }

    void insert(const string &word) {
        int cur = 0;
        for (int i = 0; i < (int)word.size(); i++) {
            int c = word[i] - 'a';
            if (nodes[cur].children[c] == -1) {
                nodes[cur].children[c] = nodes.size();
                nodes.emplace_back();
            }
            cur = nodes[cur].children[c];
        }
        nodes[cur].isEnd = true;
    }

    bool search(const string &word) {
        int cur = 0;
        for (int i = 0; i < (int)word.size(); i++) {
            int c = word[i] - 'a';
            if (nodes[cur].children[c] == -1) return false;
            cur = nodes[cur].children[c];
        }
        return nodes[cur].isEnd;
    }

    bool startsWith(const string &prefix) {
        int cur = 0;
        for (int i = 0; i < (int)prefix.size(); i++) {
            int c = prefix[i] - 'a';
            if (nodes[cur].children[c] == -1) return false;
            cur = nodes[cur].children[c];
        }
        return true;
    }
};

int main() {
    Trie t;
    t.insert("apple");
    t.insert("app");
    t.insert("application");
    cout << t.search("apple")       << "\n"; // 1
    cout << t.search("app")         << "\n"; // 1
    cout << t.search("appl")        << "\n"; // 0 (not inserted)
    cout << t.startsWith("appl")    << "\n"; // 1
    cout << t.startsWith("ban")     << "\n"; // 0
    return 0;
}
