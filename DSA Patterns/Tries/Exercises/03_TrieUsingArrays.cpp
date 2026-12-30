/*
 * QUESTION:
 * Implement a Trie using a flat 2D array (instead of dynamic node pointers)
 * for faster constant-time character transitions.
 *
 * Support:
 *   - insert(word)
 *   - search(word)  -> exact match
 *   - startsWith(prefix) -> prefix match
 *
 * Constraint: All characters are lowercase English letters ('a'-'z').
 * Maximum nodes = MAXN (pre-allocated).
 *
 * Example:
 *   Insert: "hello", "world", "hell"
 *   search("hell")    -> true
 *   search("hello")   -> true
 *   search("he")      -> false
 *   startsWith("wor") -> true
 *   startsWith("xyz") -> false
 *
 * TIME COMPLEXITY:
 *   Insert / Search / StartsWith : O(L)  where L = length of word/prefix
 *   Character transition         : O(1)  (array index, no hash overhead)
 *
 * SPACE COMPLEXITY:
 *   O(MAXN * 26)  pre-allocated regardless of actual words inserted
 *
 * INTUITION (How to think about this):
 *   - Instead of allocating a new TrieNode struct each time, pre-allocate
 *     a 2D array: trie[node_id][char_index] = child_node_id.
 *   - trie[0] is the root. We maintain a counter `cnt` to give each new
 *     node a unique integer ID (starting from 1).
 *   - isEnd[node_id] tells us if a word ends at that node.
 *   - Character transitions become simple array lookups: O(1) with no
 *     pointer chasing or hashing, making it faster in practice
 *     (better cache locality) compared to pointer-based or hashmap tries.
 *   - This is the preferred implementation in competitive programming
 *     because of speed and simplicity.
 */

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005; // maximum number of trie nodes

int trie[MAXN][26]; // trie[node][char] = child node id (0 means no child)
bool isEnd[MAXN];   // isEnd[node] = true if a word ends at this node
int cnt = 1;        // node id counter; 0 is reserved for "null/no child"

void insert(const string& word) {
    int node = 0; // start at root (node 0)
    for (int i = 0; i < (int)word.size(); i++) {
        int idx = word[i] - 'a';
        if (trie[node][idx] == 0) {
            trie[node][idx] = cnt++; // assign new node id
        }
        node = trie[node][idx];
    }
    isEnd[node] = true;
}

bool search(const string& word) {
    int node = 0;
    for (int i = 0; i < (int)word.size(); i++) {
        int idx = word[i] - 'a';
        if (trie[node][idx] == 0) return false;
        node = trie[node][idx];
    }
    return isEnd[node];
}

bool startsWith(const string& prefix) {
    int node = 0;
    for (int i = 0; i < (int)prefix.size(); i++) {
        int idx = prefix[i] - 'a';
        if (trie[node][idx] == 0) return false;
        node = trie[node][idx];
    }
    return true;
}

void resetTrie() {
    // Clear only the nodes that were actually used
    for (int i = 0; i < cnt; i++) {
        for (int j = 0; j < 26; j++) trie[i][j] = 0;
        isEnd[i] = false;
    }
    cnt = 1;
}

int main() {
    insert("hello");
    insert("world");
    insert("hell");
    insert("he");
    insert("help");

    cout << "search(\"hell\")    : " << (search("hell")    ? "true" : "false") << "\n"; // true
    cout << "search(\"hello\")   : " << (search("hello")   ? "true" : "false") << "\n"; // true
    cout << "search(\"he\")      : " << (search("he")      ? "true" : "false") << "\n"; // true
    cout << "search(\"hel\")     : " << (search("hel")     ? "true" : "false") << "\n"; // false
    cout << "startsWith(\"hel\") : " << (startsWith("hel") ? "true" : "false") << "\n"; // true
    cout << "startsWith(\"wor\") : " << (startsWith("wor") ? "true" : "false") << "\n"; // true
    cout << "startsWith(\"xyz\") : " << (startsWith("xyz") ? "true" : "false") << "\n"; // false

    return 0;
}
