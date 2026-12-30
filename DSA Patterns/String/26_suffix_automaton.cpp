/*
 * QUESTION:
 * Suffix Automaton (SAM)
 * Build the minimal DFA that accepts all substrings of string s.
 * Used for: counting distinct substrings, pattern search, LCS of multiple strings.
 * Input: String s
 * Output: Number of distinct substrings (demonstration)
 *
 * INTUITION:
 * A Suffix Automaton is the smallest DFA that recognizes all substrings of s.
 * It has at most 2n states and 3n transitions (linear!).
 *
 * Each state represents an equivalence class of ending positions (endpos set).
 * Two substrings are in the same state if they end at exactly the same positions.
 *
 * Key concepts:
 * - last: the most recently added state (corresponds to the longest suffix so far)
 * - link[v]: suffix link — points to state whose endpos set is the smallest
 *             strict superset of state v's endpos set.
 * - len[v]: length of the longest string in state v's equivalence class.
 *
 * Incremental construction (add one char at a time):
 * 1. Create new state 'cur' with len[cur] = len[last]+1.
 * 2. Walk up suffix links from 'last'. For each ancestor p:
 *    - If no transition on c: add transition p→cur.
 *    - Else: let q = trans[p][c].
 *      If len[q] == len[p]+1: link[cur] = q. Done.
 *      Else: clone q into clone. link[cur] = link[q] = clone.
 *            Redirect all ancestors' transitions from q to clone.
 * 3. Update last = cur.
 *
 * Count distinct substrings: sum over all states v (except root) of (len[v] - len[link[v]])
 *
 * TC: O(n) construction (amortized), O(n) query
 * SC: O(n) — at most 2n states, 3n transitions
 */

#include <bits/stdc++.h>
using namespace std;

const int ALPHA = 26;

struct SAM {
    struct State {
        int len, link;
        int next[ALPHA];
        State() : len(0), link(-1) { fill(next, next+ALPHA, -1); }
    };
    vector<State> st;
    int last;

    SAM() { st.emplace_back(); last = 0; }

    void extend(int c) {
        int cur = st.size();
        st.emplace_back();
        st[cur].len = st[last].len + 1;
        int p = last;
        while (p != -1 && st[p].next[c] == -1) {
            st[p].next[c] = cur;
            p = st[p].link;
        }
        if (p == -1) {
            st[cur].link = 0;
        } else {
            int q = st[p].next[c];
            if (st[p].len + 1 == st[q].len) {
                st[cur].link = q;
            } else {
                int clone = st.size();
                st.push_back(st[q]);
                st[clone].len = st[p].len + 1;
                while (p != -1 && st[p].next[c] == q) {
                    st[p].next[c] = clone;
                    p = st[p].link;
                }
                st[q].link = st[cur].link = clone;
            }
        }
        last = cur;
    }

    long long countDistinct() {
        long long ans = 0;
        for (int i = 1; i < (int)st.size(); i++)
            ans += st[i].len - st[st[i].link].len;
        return ans;
    }

    bool contains(const string &p) {
        int cur = 0;
        for (int i = 0; i < (int)p.size(); i++) {
            int c = p[i] - 'a';
            if (st[cur].next[c] == -1) return false;
            cur = st[cur].next[c];
        }
        return true;
    }
};

int main() {
    string s = "abab";
    SAM sam;
    for (int i = 0; i < (int)s.size(); i++) sam.extend(s[i] - 'a');
    cout << "Distinct substrings: " << sam.countDistinct() << "\n"; // 7
    cout << sam.contains("aba") << "\n";  // 1
    cout << sam.contains("bab") << "\n";  // 1
    cout << sam.contains("abc") << "\n";  // 0
    return 0;
}
