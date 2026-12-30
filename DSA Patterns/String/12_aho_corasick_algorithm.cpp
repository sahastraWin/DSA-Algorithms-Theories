/*
 * QUESTION:
 * Aho-Corasick Algorithm
 * Simultaneously search for multiple patterns in a text using a trie
 * augmented with failure (suffix) links — like KMP extended to multiple patterns.
 * Input: Text t, List of patterns
 * Output: All (pattern_index, start_index) occurrences in t
 *
 * INTUITION:
 * Build a trie of all patterns. Each node represents a prefix of some pattern.
 * Then add "failure links" (similar to KMP's LPS):
 *   fail[u] = longest proper suffix of the string at u that is also a prefix
 *             of some pattern in the trie.
 * Also add "output links" to chain patterns that are suffixes of the current node.
 *
 * Phase 1 — Build trie: insert all patterns normally.
 * Phase 2 — Build fail links via BFS from root:
 *   For root's children: fail = root.
 *   For deeper node v (child of u via char c):
 *     fail[v] = goto(fail[u], c) — follow fail link and take same char.
 * Phase 3 — Search: traverse text through automaton.
 *   On char c at node u: follow goto/fail until transition exists.
 *   At each node, follow output links to report all patterns ending here.
 *
 * Key insight: we never go back in the text (like KMP) even across multiple patterns!
 *
 * TC: O(sum_of_pattern_lengths + n + number_of_matches) — fully linear
 * SC: O(sum_of_pattern_lengths * ALPHA) — trie storage (ALPHA = alphabet size)
 */

#include <bits/stdc++.h>
using namespace std;

const int ALPHA = 26;

struct AhoCorasick {
    vector<array<int, ALPHA>> go;
    vector<int> fail, out;

    AhoCorasick() {
        go.push_back({});
        fill(go[0].begin(), go[0].end(), -1);
        fail.push_back(0);
        out.push_back(-1);
    }

    void insert(const string &s, int idx) {
        int cur = 0;
        for (int i = 0; i < (int)s.size(); i++) {
            int c = s[i] - 'a';
            if (go[cur][c] == -1) {
                go[cur][c] = go.size();
                go.push_back({});
                fill(go.back().begin(), go.back().end(), -1);
                fail.push_back(0);
                out.push_back(-1);
            }
            cur = go[cur][c];
        }
        out[cur] = idx;
    }

    void build() {
        queue<int> q;
        for (int c = 0; c < ALPHA; c++) {
            if (go[0][c] == -1) go[0][c] = 0;
            else { fail[go[0][c]] = 0; q.push(go[0][c]); }
        }
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int c = 0; c < ALPHA; c++) {
                if (go[u][c] == -1) {
                    go[u][c] = go[fail[u]][c];
                } else {
                    fail[go[u][c]] = go[fail[u]][c];
                    q.push(go[u][c]);
                }
            }
        }
    }

    // returns (pattern_index, end_position) pairs
    vector<pair<int,int>> search(const string &t, const vector<string> &pats) {
        vector<pair<int,int>> result;
        int cur = 0;
        for (int i = 0; i < (int)t.size(); i++) {
            cur = go[cur][t[i] - 'a'];
            int tmp = cur;
            while (tmp > 0) {
                if (out[tmp] != -1)
                    result.push_back({out[tmp], i - (int)pats[out[tmp]].size() + 1});
                tmp = fail[tmp];
            }
        }
        return result;
    }
};

int main() {
    vector<string> pats = {"he", "she", "his", "hers"};
    string t = "ahishers";
    AhoCorasick ac;
    for (int i = 0; i < (int)pats.size(); i++) ac.insert(pats[i], i);
    ac.build();
    auto res = ac.search(t, pats);
    for (int i = 0; i < (int)res.size(); i++)
        cout << "Pattern \"" << pats[res[i].first] << "\" at index " << res[i].second << "\n";
    return 0;
}
