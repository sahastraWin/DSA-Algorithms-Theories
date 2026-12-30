/*
 * QUESTION:
 * Given an array of N non-negative integers, find the maximum XOR value
 * possible from any two elements in the array.
 * (The two elements can be the same element, i.e., same index used twice,
 *  OR use distinct indices - here we use distinct indices for max XOR pair.)
 *
 * Input : arr = {3, 10, 5, 25, 2, 8}
 * Output: 28   (25 XOR 5 = 28)
 *
 * Input : arr = {0, 0, 0, 0}
 * Output: 0
 *
 * Input : arr = {14, 70, 53, 83, 49, 91, 36, 80, 92, 51}
 * Output: 127  (91 XOR 36 = 127)
 *
 * TIME COMPLEXITY:
 *   Building trie : O(N * 32) = O(N)
 *   Querying      : O(N * 32) = O(N)
 *   Total         : O(N)
 *
 * SPACE COMPLEXITY:
 *   O(N * 32) for the trie nodes
 *
 * INTUITION (How to think about this):
 *   - Brute force: try all pairs O(N^2). We want O(N).
 *   - Key insight: XOR is bit-independent. To maximize XOR, we want each bit
 *     position (from MSB to LSB) to be 1. A bit is 1 when the two numbers
 *     differ at that position.
 *   - Strategy: Insert ALL numbers into the binary trie first.
 *     Then, for EACH number x in the array, query the trie to find the number y
 *     already in the trie that gives maximum XOR with x.
 *   - For the query, greedily go to the OPPOSITE bit at each level.
 *     "If x has bit 1 here, find a number with bit 0 here to get XOR=1."
 *   - Answer = max over all x of (maxXOR(x) from trie).
 *   - This greedy works because bit i contributes 2^i to the XOR, which is
 *     more than the sum of all lower bits (2^(i-1) + ... + 1 = 2^i - 1 < 2^i).
 *     So always maximize higher bits first.
 */

#include <bits/stdc++.h>
using namespace std;

const int BITS = 30;

struct TrieNode {
    TrieNode* children[2];
    TrieNode() {
        children[0] = nullptr;
        children[1] = nullptr;
    }
};

TrieNode* root;

void insert(int num) {
    TrieNode* node = root;
    for (int i = BITS; i >= 0; i--) {
        int bit = (num >> i) & 1;
        if (node->children[bit] == nullptr) {
            node->children[bit] = new TrieNode();
        }
        node = node->children[bit];
    }
}

int queryMaxXOR(int num) {
    TrieNode* node = root;
    int result = 0;
    for (int i = BITS; i >= 0; i--) {
        int bit = (num >> i) & 1;
        int want = 1 - bit; // opposite bit gives XOR bit = 1
        if (node->children[want] != nullptr) {
            result |= (1 << i);
            node = node->children[want];
        } else {
            node = node->children[bit];
        }
    }
    return result;
}

int findMaxXOR(vector<int>& arr) {
    int n = arr.size();
    root = new TrieNode();

    // Insert all numbers first
    for (int i = 0; i < n; i++) {
        insert(arr[i]);
    }

    int maxXor = 0;
    // Query each number for max XOR with any other in trie
    for (int i = 0; i < n; i++) {
        maxXor = max(maxXor, queryMaxXOR(arr[i]));
    }

    return maxXor;
}

int main() {
    vector<int> arr1 = {3, 10, 5, 25, 2, 8};
    cout << "Array: 3 10 5 25 2 8\n";
    cout << "Maximum XOR = " << findMaxXOR(arr1) << "\n\n"; // 28

    root = new TrieNode();
    vector<int> arr2 = {14, 70, 53, 83, 49, 91, 36, 80, 92, 51};
    cout << "Array: 14 70 53 83 49 91 36 80 92 51\n";
    cout << "Maximum XOR = " << findMaxXOR(arr2) << "\n\n"; // 127

    root = new TrieNode();
    vector<int> arr3 = {0, 0, 0};
    cout << "Array: 0 0 0\n";
    cout << "Maximum XOR = " << findMaxXOR(arr3) << "\n"; // 0

    return 0;
}
