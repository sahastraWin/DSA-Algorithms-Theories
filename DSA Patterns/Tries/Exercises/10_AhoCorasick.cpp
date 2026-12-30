/*
 * QUESTION:
 * Given a text string T and a set of pattern strings P = {p1, p2, ..., pk},
 * find all occurrences of every pattern in the text.
 * (Multi-pattern string matching)
 *
 * This is the Aho-Corasick Automaton: a trie with FAILURE LINKS added.
 *
 * Input:
 *   Text     : "aahophetheraphael"
 *   Patterns : {"he", "she", "his", "hers"}
 *
 * Output (0-indexed end positions):
 *   "he" found at positions: 1, 7, 14
 *   "she" -> not found in this text
 *   "his" -> not found
 *   "hers" -> not found
 *   (Standard example: text = "ahishers", patterns = {he, she, his, hers})
 *
 * TIME COMPLEXITY:
 *   Build trie + failure links : O(sum of |patterns| * alphabet_size)
 *   Search                     : O(|text| + number_of_matches)
 *   Total                      : O(sum_patterns + |text| + matches)
 *
 * SPACE COMPLEXITY:
 *   O(sum of |patterns| * 26)  for trie and failure links
 *
 * INTUITION (How to think about this):
 *   - Build a trie of all patterns.
 *   - The trie tells us where to go on a match. But what if we mismatch?
 *   - FAILURE LINK (suffix link): for each node u, fail[u] = the node representing
 *     the longest PROPER suffix of the string at u that is also a PREFIX of
 *     some pattern. Think of it as "if matching fails here, where should I fall back?"
 *   - OUTPUT LINK: for each node u, out[u] = the set of patterns ending at u
 *     (either directly via isEnd, or reachable via suffix/output links).
 *   - Build failure links using BFS (level-order from root).
 *   - During search: process text character by character. Use the goto function
 *     (trie transition or failure link fallback) to advance. At each position,
 *     follow output links to report all matching patterns.
 *   - This gives O(N+M) instead of O(N*M*k) brute force.
 */

#include <bits/stdc++.h>
using namespace std;

struct AhoCorasick {
    vector<array<int,26>> go;  // trie transitions
    vector<int> fail;          // failure links
    vector<int> out;           // bitmask of patterns ending at this node
    int sz;

    AhoCorasick() {
        go.push_back({});
        fill(go[0].begin(), go[0].end(), -1);
        fail.push_back(0);
        out.push_back(0);
        sz = 1;
    }

    // Insert pattern and record its index (as bit in bitmask)
    void insert(const string& pat, int idx) {
        int cur = 0;
        for (int i = 0; i < (int)pat.size(); i++) {
            int c = pat[i] - 'a';
            if (go[cur][c] == -1) {
                go.push_back({});
                fill(go[sz].begin(), go[sz].end(), -1);
                fail.push_back(0);
                out.push_back(0);
                go[cur][c] = sz++;
            }
            cur = go[cur][c];
        }
        out[cur] |= (1 << idx); // mark pattern idx ends here
    }

    // Build failure links using BFS
    void build() {
        queue<int> q;
        // Root's children: fail = root (0)
        for (int c = 0; c < 26; c++) {
            if (go[0][c] == -1) {
                go[0][c] = 0; // missing transitions from root go back to root
            } else {
                fail[go[0][c]] = 0;
                q.push(go[0][c]);
            }
        }

        while (!q.empty()) {
            int u = q.front(); q.pop();
            out[u] |= out[fail[u]]; // propagate output through failure link

            for (int c = 0; c < 26; c++) {
                if (go[u][c] == -1) {
                    // Missing transition: follow failure link
                    go[u][c] = go[fail[u]][c];
                } else {
                    fail[go[u][c]] = go[fail[u]][c];
                    q.push(go[u][c]);
                }
            }
        }
    }

    // Search for all patterns in text; returns map: pattern_idx -> list of end positions
    vector<vector<int>> search(const string& text, int numPatterns) {
        vector<vector<int>> result(numPatterns);
        int cur = 0;
        for (int i = 0; i < (int)text.size(); i++) {
            int c = text[i] - 'a';
            cur = go[cur][c];
            // Report all patterns ending at this position
            for (int j = 0; j < numPatterns; j++) {
                if (out[cur] & (1 << j)) {
                    result[j].push_back(i); // 0-based end position
                }
            }
        }
        return result;
    }
};

int main() {
    string text = "ahishers";
    vector<string> patterns = {"he", "she", "his", "hers"};
    int numPat = patterns.size();

    AhoCorasick ac;
    for (int i = 0; i < numPat; i++) {
        ac.insert(patterns[i], i);
    }
    ac.build();

    vector<vector<int>> results = ac.search(text, numPat);

    cout << "Text: \"" << text << "\"\n\n";
    for (int i = 0; i < numPat; i++) {
        cout << "Pattern \"" << patterns[i] << "\" found at end positions (0-based): ";
        if (results[i].empty()) {
            cout << "not found";
        } else {
            for (int j = 0; j < (int)results[i].size(); j++) {
                cout << results[i][j];
                if (j + 1 < (int)results[i].size()) cout << ", ";
            }
        }
        cout << "\n";
    }

    return 0;
}
