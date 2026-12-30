/*
 * QUESTION:
 * Suffix Tree
 * A compressed trie of all suffixes of string s, enabling O(m) pattern search
 * and many other powerful string queries.
 * Input: String s, pattern p
 * Output: Whether p occurs in s (pattern search)
 *
 * INTUITION:
 * A Suffix Trie has all n suffixes as root-to-leaf paths — but it has O(n^2) nodes.
 * A Suffix Tree compresses this by merging chains of single-child nodes into
 * single edges labeled with substrings (represented as [start, end] index pairs).
 * Result: O(n) nodes and edges.
 *
 * Each edge is labeled with a substring of s.
 * Every suffix of s corresponds to a root-to-leaf path.
 * Crucially: any internal node has ≥ 2 children (compressed!).
 *
 * Pattern search: follow edges matching p character by character.
 *   - If we can traverse all m characters of p → p is a substring of s. O(m).
 *   - At each node, find the edge whose first character matches current char.
 *   - Then match along that edge character by character.
 *
 * Ukkonen's Algorithm builds the suffix tree in O(n) using:
 *   - Active point (node, edge, length)
 *   - Remainder count
 *   - Suffix links for O(1) fallback after each extension
 *
 * Here we implement a simplified (readable) O(n^2) construction for clarity.
 * For competitive programming, Ukkonen's O(n) is preferred.
 *
 * TC: O(n^2) construction (simplified), O(m) search
 * SC: O(n^2) nodes in worst case
 */

#include <bits/stdc++.h>
using namespace std;

struct SuffixTree {
    struct Node {
        map<char, int> children;
        int start, end; // edge label = s[start..end]
        Node(int s, int e) : start(s), end(e) {}
    };
    vector<Node> nodes;
    string s;

    SuffixTree(const string &str) : s(str + "$") {
        nodes.emplace_back(-1, -1); // root = node 0
        int n = s.size();
        for (int i = 0; i < n; i++) insertSuffix(i);
    }

    void insertSuffix(int suffixStart) {
        int cur = 0;
        for (int i = suffixStart; i < (int)s.size(); ) {
            char c = s[i];
            if (!nodes[cur].children.count(c)) {
                nodes.emplace_back(i, (int)s.size() - 1);
                nodes[cur].children[c] = nodes.size() - 1;
                return;
            }
            int nxt = nodes[cur].children[c];
            int edgeStart = nodes[nxt].start;
            int edgeEnd   = nodes[nxt].end;
            int j = edgeStart;
            while (j <= edgeEnd && i < (int)s.size() && s[j] == s[i]) { j++; i++; }
            if (j > edgeEnd) { cur = nxt; continue; }
            // split
            int mid = nodes.size();
            nodes.emplace_back(edgeStart, j - 1);
            nodes[cur].children[c] = mid;
            nodes[mid].children[s[j]] = nxt;
            nodes[nxt].start = j;
            nodes.emplace_back(i, (int)s.size() - 1);
            nodes[mid].children[s[i]] = nodes.size() - 1;
            return;
        }
    }

    bool search(const string &p) {
        int cur = 0;
        for (int i = 0; i < (int)p.size(); ) {
            char c = p[i];
            if (!nodes[cur].children.count(c)) return false;
            int nxt = nodes[cur].children[c];
            int j = nodes[nxt].start;
            while (j <= nodes[nxt].end && i < (int)p.size()) {
                if (s[j] != p[i]) return false;
                i++; j++;
            }
            cur = nxt;
        }
        return true;
    }
};

int main() {
    SuffixTree st("banana");
    cout << st.search("ana")  << "\n"; // 1
    cout << st.search("nan")  << "\n"; // 1
    cout << st.search("xyz")  << "\n"; // 0
    return 0;
}
