/*
 * QUESTION:
 * XOR Trie (Binary Trie)
 * A trie built on binary representations of integers.
 * Used to find the maximum XOR of a number with any number in a set.
 * Input: Array of integers, then queries asking for max XOR with a given number
 * Output: Maximum XOR achievable
 *
 * INTUITION:
 * XOR of two numbers: each bit is 1 iff the corresponding bits differ.
 * To maximize XOR with number x: at each bit position (from MSB to LSB),
 * we want the opposite bit. So greedily pick the child that gives the
 * opposite bit — this maximizes the contribution of that bit position.
 *
 * Build a binary trie where each number is represented as its 32-bit binary string.
 * Insert: walk root to leaf (bit 31 down to bit 0). Create nodes as needed.
 * Query max XOR with x:
 *   At each bit i (from MSB), compute desired = 1 - bit_i(x).
 *   If child[desired] exists: go there (XOR bit = 1), add 2^i to answer.
 *   Else: go to child[1-desired] (XOR bit = 0).
 *
 * This is a greedy strategy: maximize contribution bit by bit from MSB.
 * Since higher bits contribute more (2^i >> 2^(i-1)), greedy is globally optimal.
 *
 * Applications: maximum XOR pair in array, maximum XOR subarray (using prefix XOR),
 *               competitive programming bit manipulation problems.
 *
 * TC: O(32 * n) = O(n) for n insertions; O(32) = O(1) per query
 * SC: O(32 * n) — each number contributes at most 32 nodes
 */

#include <bits/stdc++.h>
using namespace std;

struct XORTrie {
    int children[2];
    XORTrie() { children[0] = children[1] = -1; }
};

vector<XORTrie> nodes;

void init() { nodes.clear(); nodes.emplace_back(); }

void insert(int num) {
    int cur = 0;
    for (int i = 31; i >= 0; i--) {
        int bit = (num >> i) & 1;
        if (nodes[cur].children[bit] == -1) {
            nodes[cur].children[bit] = nodes.size();
            nodes.emplace_back();
        }
        cur = nodes[cur].children[bit];
    }
}

int maxXOR(int x) {
    int cur = 0, result = 0;
    for (int i = 31; i >= 0; i--) {
        int bit = (x >> i) & 1;
        int want = 1 - bit; // opposite bit maximizes XOR
        if (nodes[cur].children[want] != -1) {
            result |= (1 << i);
            cur = nodes[cur].children[want];
        } else {
            cur = nodes[cur].children[bit];
        }
    }
    return result;
}

int findMaxXORPair(vector<int> &arr) {
    init();
    int ans = 0;
    for (int i = 0; i < (int)arr.size(); i++) {
        insert(arr[i]);
        ans = max(ans, maxXOR(arr[i]));
    }
    return ans;
}

int main() {
    vector<int> arr = {3, 10, 5, 25, 2, 8};
    cout << findMaxXORPair(arr) << "\n"; // 28 (5 XOR 25 = 28)

    init();
    insert(6); insert(3); insert(5);
    cout << maxXOR(7) << "\n"; // 5 XOR 2? query: 7 XOR 6 = 1, 7 XOR 3 = 4, 7 XOR 5 = 2 → max=4
    return 0;
}
