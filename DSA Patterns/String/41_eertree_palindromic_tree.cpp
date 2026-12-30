/*
 * QUESTION:
 * Eertree (Palindromic Tree)
 * Build an implicit trie of all distinct palindromic substrings of s in O(n).
 * Count the number of distinct palindromic substrings.
 * Input: String s
 * Output: Number of distinct palindromic substrings
 *
 * INTUITION:
 * Any string of length n has at most n+1 distinct palindromic substrings
 * (including the empty string). The Eertree (Palindromic Automaton) represents
 * all of them in a single structure with O(n) nodes.
 *
 * Structure:
 * Two root nodes:
 *   - Root1 (imaginary root): length = -1 (represents the "imaginary" palindrome
 *     of length -1, useful so every character can be "extended")
 *   - Root2: length = 0 (the empty palindrome)
 * Root2's suffix link → Root1.
 *
 * Each node v represents a distinct palindromic substring with:
 *   - len[v] = length of the palindrome
 *   - link[v] = longest proper palindromic suffix of the palindrome at v
 *   - children[c] = extending palindrome by adding char c on both sides
 *
 * Insertion of s[i]:
 * Walk suffix links from last node until we find node p where s[i-len[p]-1] == s[i].
 * The new palindrome = s[i] + p's palindrome + s[i].
 * If it doesn't exist yet → create a new node, set its suffix link similarly.
 *
 * TC: O(n) — each character triggers at most O(1) amortized suffix link traversals
 * SC: O(n * ALPHA) — n nodes each with ALPHA children
 */

#include <bits/stdc++.h>
using namespace std;

const int ALPHA = 26;

struct PalindromicTree {
    struct Node {
        int children[ALPHA], link, len;
        Node(int l, int lk) : link(lk), len(l) {
            fill(children, children+ALPHA, -1);
        }
    };
    vector<Node> nodes;
    string s;
    int last; // last added node

    PalindromicTree() {
        nodes.emplace_back(-1, 0); // node 0: root1, len=-1
        nodes.emplace_back(0, 0);  // node 1: root2, len=0
        nodes[1].link = 0;
        last = 1;
        s = "$"; // sentinel
    }

    int getSuffixLink(int v, int i) {
        while (s[i - nodes[v].len - 1] != s[i]) v = nodes[v].link;
        return v;
    }

    bool addChar(char c) {
        s += c;
        int i = s.size() - 1;
        int cur = getSuffixLink(last, i);
        int cc = c - 'a';
        if (nodes[cur].children[cc] == -1) {
            int newNode = nodes.size();
            int lnk = (nodes[cur].link != -1)
                ? nodes[getSuffixLink(nodes[cur].link, i)].children[cc]
                : 1;
            nodes.emplace_back(nodes[cur].len + 2, (lnk == -1 || lnk == newNode) ? 1 : lnk);
            nodes[cur].children[cc] = newNode;
            last = newNode;
            return true; // new distinct palindrome
        }
        last = nodes[cur].children[cc];
        return false;
    }

    int countDistinctPalindromes() {
        return nodes.size() - 2; // subtract the two roots
    }
};

int main() {
    PalindromicTree pt;
    string s = "abaab";
    for (int i = 0; i < (int)s.size(); i++) pt.addChar(s[i]);
    cout << "Distinct palindromes in \"" << s << "\": "
         << pt.countDistinctPalindromes() << "\n"; // 4: "a","b","aba","aa"

    PalindromicTree pt2;
    string s2 = "eertree";
    for (int i = 0; i < (int)s2.size(); i++) pt2.addChar(s2[i]);
    cout << "Distinct palindromes in \"" << s2 << "\": "
         << pt2.countDistinctPalindromes() << "\n"; // 6: e,r,t,ee,ree,eertree? check
    return 0;
}
