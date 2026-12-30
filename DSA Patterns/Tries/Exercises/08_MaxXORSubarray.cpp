/*
 * QUESTION:
 * Given an array of N non-negative integers, find the maximum XOR of any
 * contiguous subarray.
 *
 * A subarray is a contiguous part of the array arr[l..r] (0-indexed).
 * XOR of arr[l..r] = prefix[r+1] XOR prefix[l]
 * where prefix[i] = arr[0] XOR arr[1] XOR ... XOR arr[i-1], prefix[0] = 0.
 *
 * Input : arr = {8, 1, 2, 12}
 * Output: 15   (subarray {1, 2, 12} = 1^2^12 = 15)
 *
 * Input : arr = {4, 6}
 * Output: 6    (subarray {6})
 *
 * Input : arr = {3, 8, 2, 5}
 * Output: 11   (subarray {3,8} = 3^8 = 11)
 *
 * TIME COMPLEXITY:
 *   O(N * 32) = O(N)
 *
 * SPACE COMPLEXITY:
 *   O(N * 32) = O(N) for trie nodes
 *
 * INTUITION (How to think about this):
 *   - Brute force over all subarrays is O(N^2).
 *   - Key trick: XOR of subarray arr[l..r] = prefix[r+1] XOR prefix[l].
 *     So we need to maximize prefix[i] XOR prefix[j] for i > j,
 *     which reduces to the "maximum XOR pair" problem on the prefix XOR array!
 *   - Algorithm:
 *     1. Compute prefix XOR values one by one.
 *     2. After computing prefix[i+1], query the trie for the stored
 *        prefix values prefix[0..i] to find maximum XOR with prefix[i+1].
 *     3. Insert prefix[i+1] into the trie.
 *     4. Track the global maximum.
 *   - Why insert BEFORE querying vs after? We insert prefix[0]=0 first,
 *     then for each new prefix, query then insert (so we can pick l==r+1
 *     which means single element subarrays).
 *   - Combining prefix XOR with binary trie is a classic CP pattern.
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
        int want = 1 - bit;
        if (node->children[want] != nullptr) {
            result |= (1 << i);
            node = node->children[want];
        } else {
            node = node->children[bit];
        }
    }
    return result;
}

int maxSubarrayXOR(vector<int>& arr) {
    int n = arr.size();
    root = new TrieNode();

    int prefixXor = 0;
    int maxXor = 0;

    // Insert prefix[0] = 0 before starting
    insert(0);

    for (int i = 0; i < n; i++) {
        prefixXor ^= arr[i]; // prefix[i+1]

        // Find best prefix[j] in trie to maximize prefix[i+1] XOR prefix[j]
        maxXor = max(maxXor, queryMaxXOR(prefixXor));

        // Insert this prefix value for future use
        insert(prefixXor);
    }

    return maxXor;
}

int main() {
    vector<int> arr1 = {8, 1, 2, 12};
    cout << "Array: 8 1 2 12\n";
    cout << "Max Subarray XOR = " << maxSubarrayXOR(arr1) << "\n\n"; // 15

    root = new TrieNode();
    vector<int> arr2 = {4, 6};
    cout << "Array: 4 6\n";
    cout << "Max Subarray XOR = " << maxSubarrayXOR(arr2) << "\n\n"; // 6

    root = new TrieNode();
    vector<int> arr3 = {3, 8, 2, 5};
    cout << "Array: 3 8 2 5\n";
    cout << "Max Subarray XOR = " << maxSubarrayXOR(arr3) << "\n"; // 11

    return 0;
}
