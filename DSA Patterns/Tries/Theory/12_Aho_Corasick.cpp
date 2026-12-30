/*
 * Aho-Corasick - Trie + Failure Links (Advanced)
 * Theory code from the "Tries" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

struct AhoCorasick {
    struct Node {
        int children[26];
        int fail;           // failure link
        vector<int> output; // pattern indices ending here

        Node() : fail(0) {
            fill(children, children + 26, -1);
        }
    };

    vector<Node> nodes;

    AhoCorasick() { nodes.emplace_back(); }

    void insert(string& pattern, int idx) {
        int curr = 0;
        for (char c : pattern) {
            int ci = c - 'a';
            if (nodes[curr].children[ci] == -1) {
                nodes[curr].children[ci] = nodes.size();
                nodes.emplace_back();
            }
            curr = nodes[curr].children[ci];
        }
        nodes[curr].output.push_back(idx);
    }

    void build() {
        queue<int> q;

        // Initialize: root's children get fail link to root
        for (int c = 0; c < 26; c++) {
            if (nodes[0].children[c] == -1)
                nodes[0].children[c] = 0;    // missing child → root
            else {
                nodes[nodes[0].children[c]].fail = 0;
                q.push(nodes[0].children[c]);
            }
        }

        while (!q.empty()) {
            int curr = q.front(); q.pop();

            for (int c = 0; c < 26; c++) {
                int child = nodes[curr].children[c];

                if (child == -1) {
                    // Missing child → follow fail link
                    nodes[curr].children[c] = nodes[nodes[curr].fail].children[c];
                } else {
                    nodes[child].fail = nodes[nodes[curr].fail].children[c];
                    // Inherit output from fail link
                    auto& fout = nodes[nodes[child].fail].output;
                    nodes[child].output.insert(
                        nodes[child].output.end(), fout.begin(), fout.end()
                    );
                    q.push(child);
                }
            }
        }
    }

    // Search text and return all (pattern_idx, position) matches
    vector<pair<int,int>> search(string& text) {
        vector<pair<int,int>> matches;
        int curr = 0;

        for (int i = 0; i < (int)text.size(); i++) {
            curr = nodes[curr].children[text[i] - 'a'];
            for (int patIdx : nodes[curr].output)
                matches.push_back({patIdx, i});
        }

        return matches;
    }
};

int main() {
    vector<string> p = {"he", "she", "his", "hers"};
    AhoCorasick ac;
    for (int i = 0; i < 4; i++) ac.insert(p[i], i);
    ac.build();
    string t = "ushers";
    assert(ac.search(t).size() == 3);            // she, he, hers
    cout << "Aho-Corasick: all checks passed\n";
    return 0;
}
