#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ============================================================================
// 18. AHO-CORASICK AUTOMATON
// ============================================================================
/*
INTUITION:
  AHO-CORASICK finds ALL occurrences of MULTIPLE PATTERNS in a text simultaneously.
  Naive: k patterns × O(n) each = O(k*n). Aho-Corasick: O(n + total_pattern_len + matches).

  STRUCTURE: a Trie with additional FAILURE LINKS (also called suffix links).
  failure[u] = longest proper suffix of the string represented by node u
               that is also a PREFIX in the trie.

  BUILDING:
    Build trie from all patterns.
    BFS to compute failure links:
      failure[root] = root.
      For each child c of node u: failure[c] = goto(failure[u], char(c)).
    OUTPUT LINKS: failure[u] → failure[failure[u]] → ... chains reaching
    any node that marks the end of a pattern.

  SEARCHING: walk the text character by character.
  At each position, follow transitions (or failure links if no transition).
  Whenever you reach a node with output → record a match.

  Think: Aho-Corasick is like a GPS that handles detours. If you're
  navigating through patterns and hit a dead end (character not in trie),
  instead of restarting from scratch, you follow the failure link
  (longest valid partial match) and continue from there.
*/
struct AhoCorasick {
    struct Node {
        int children[26], failure, output;
        Node() : failure(0), output(-1) { fill(children, children+26, -1); }
    };
    vector<Node> nodes;
    vector<string> patterns;

    AhoCorasick() { nodes.push_back(Node()); } // root = 0

    void addPattern(const string& s) {
        int cur = 0, patId = patterns.size();
        patterns.push_back(s);
        for (char c : s) {
            int idx = c - 'a';
            if (nodes[cur].children[idx] == -1) {
                nodes[cur].children[idx] = nodes.size();
                nodes.push_back(Node());
            }
            cur = nodes[cur].children[idx];
        }
        nodes[cur].output = patId; // mark as end of pattern
    }

    void build() {
        queue<int> q;
        // Initialize root's children: missing = point to root
        for (int i = 0; i < 26; i++) {
            if (nodes[0].children[i] == -1) nodes[0].children[i] = 0;
            else {
                nodes[nodes[0].children[i]].failure = 0;
                q.push(nodes[0].children[i]);
            }
        }
        while (!q.empty()) {
            int u = q.front(); q.pop();
            // Output link: if failure has output, chain to it
            if (nodes[nodes[u].failure].output != -1 && nodes[u].output == -1)
                nodes[u].output = nodes[nodes[u].failure].output; // simplified

            for (int i = 0; i < 26; i++) {
                if (nodes[u].children[i] == -1) {
                    // No transition: follow failure link's transition
                    nodes[u].children[i] = nodes[nodes[u].failure].children[i];
                } else {
                    nodes[nodes[u].children[i]].failure =
                        nodes[nodes[u].failure].children[i];
                    q.push(nodes[u].children[i]);
                }
            }
        }
    }

    // Returns count of pattern occurrences per pattern index
    vector<int> search(const string& text) {
        vector<int> count(patterns.size(), 0);
        int cur = 0;
        for (char c : text) {
            cur = nodes[cur].children[c - 'a'];
            int tmp = cur;
            while (tmp > 0) {
                if (nodes[tmp].output != -1) count[nodes[tmp].output]++;
                tmp = nodes[tmp].failure;
                if (nodes[tmp].output == nodes[cur].output) break; // cycle guard
            }
        }
        return count;
    }
};
/*
  Build: TC: O(total_pattern_len * 26), SC: O(total_pattern_len * 26)
  Search: TC: O(n + matches)  n = text length
*/

int main() {
    cout << "===== 18. AHO-CORASICK =====\n";
    AhoCorasick ac;
    ac.addPattern("he"); ac.addPattern("she"); ac.addPattern("his"); ac.addPattern("hers");
    ac.build();
    auto acRes = ac.search("ahishers");
    cout << "Occurrences in 'ahishers': ";
    for(int i=0;i<(int)acRes.size();i++) cout<<ac.patterns[i]<<"="<<acRes[i]<<" ";
    cout<<"\n";
    return 0;
}
