#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ============================================================================
// 17. TRIE (PREFIX TREE)
// ============================================================================
/*
INTUITION:
  A Trie stores strings by sharing COMMON PREFIXES. Each path from the root
  to a node represents a prefix. A "end" flag marks complete words.

  STRUCTURE:
    Each node has up to 26 children (for lowercase letters).
    children[c] = child node for character c (0-indexed: 'a'=0, 'b'=1, ...).

  INSERT: walk down the trie character by character. Create new nodes where needed.
  SEARCH: walk down. If any character's child is missing → word not present.
  PREFIX SEARCH: like search but don't require end flag at final node.

  ADVANTAGES:
    - Prefix search in O(L) where L = string length.
    - Autocomplete, spell-check, IP routing.
    - XOR Trie: insert binary numbers for maximum XOR queries.

  XOR TRIE: insert each number bit by bit (MSB first).
  For max XOR with x, greedily choose the opposite bit at each level
  (if x's bit is 0, go to 1; if x's bit is 1, go to 0).

  Think: a Trie is like a multi-branch tree where each EDGE is a character.
  All words sharing a prefix share the same root-to-node path.
  Like an autocomplete system — the prefix "app" leads to "apple", "apply", etc.
*/
struct Trie {
    struct Node {
        int children[26];
        bool isEnd;
        Node() : isEnd(false) { fill(children, children+26, -1); }
    };
    vector<Node> nodes;

    Trie() { nodes.push_back(Node()); } // root = node 0

    void insert(const string& s) {
        int cur = 0;
        for (char c : s) {
            int idx = c - 'a';
            if (nodes[cur].children[idx] == -1) {
                nodes[cur].children[idx] = nodes.size();
                nodes.push_back(Node());
            }
            cur = nodes[cur].children[idx];
        }
        nodes[cur].isEnd = true;
    }

    bool search(const string& s) {
        int cur = 0;
        for (char c : s) {
            int idx = c - 'a';
            if (nodes[cur].children[idx] == -1) return false;
            cur = nodes[cur].children[idx];
        }
        return nodes[cur].isEnd;
    }

    bool startsWith(const string& prefix) {
        int cur = 0;
        for (char c : prefix) {
            int idx = c - 'a';
            if (nodes[cur].children[idx] == -1) return false;
            cur = nodes[cur].children[idx];
        }
        return true;
    }
};

// XOR Trie — for maximum XOR queries
struct XORTrie {
    struct Node { int ch[2] = {-1, -1}; };
    vector<Node> nodes;
    XORTrie() { nodes.push_back(Node()); }

    void insert(int num) {
        int cur = 0;
        for (int i = 30; i >= 0; i--) {
            int bit = (num >> i) & 1;
            if (nodes[cur].ch[bit] == -1) {
                nodes[cur].ch[bit] = nodes.size();
                nodes.push_back(Node());
            }
            cur = nodes[cur].ch[bit];
        }
    }

    int maxXOR(int num) {
        int cur = 0, result = 0;
        for (int i = 30; i >= 0; i--) {
            int bit = (num >> i) & 1;
            int want = 1 - bit; // greedily want the opposite bit
            if (nodes[cur].ch[want] != -1) { cur = nodes[cur].ch[want]; result |= (1<<i); }
            else cur = nodes[cur].ch[bit];
        }
        return result;
    }
};
/*
  Insert/Search: TC: O(L) per operation, L = string length
  Space: O(ALPHABET_SIZE * total_chars) = O(26 * total_chars)
  XOR Trie: TC: O(30) per insert/query  SC: O(30 * n)
*/

int main() {
    cout << "===== 17. TRIE =====\n";
    Trie trie;
    trie.insert("apple"); trie.insert("app"); trie.insert("apply");
    cout << "search 'app': "   << trie.search("app")   << "\n"; // 1
    cout << "search 'appl': "  << trie.search("appl")  << "\n"; // 0
    cout << "prefix 'appl': "  << trie.startsWith("appl") << "\n"; // 1
    XORTrie xt;
    xt.insert(3); xt.insert(5); xt.insert(7);
    cout << "Max XOR with 2 from {3,5,7}: " << xt.maxXOR(2) << "\n"; // 5 (2^7=5)
    return 0;
}
