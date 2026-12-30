/*
 * QUESTION:
 * Given an array of N non-negative integers and a value K,
 * count the number of pairs (i, j) with i < j such that (arr[i] XOR arr[j]) < K.
 *
 * Input : arr = {1, 2, 3, 4, 5}, K = 4
 * Output: 4
 *   Pairs: (1^2)=3<4, (1^3)=2<4, (2^3)=1<4, (4^5)=1<4 -> count = 4
 *   Others: (1^4)=5>=4, (1^5)=4>=4, (2^4)=6>=4, (2^5)=7>=4, (3^4)=7>=4, (3^5)=6>=4
 *
 * Input : arr = {0, 1, 2, 3}, K = 2
 * Output: 2
 *   Pairs: (0^1)=1<2, (2^3)=1<2 -> count = 2
 *
 * TIME COMPLEXITY:
 *   Build trie query for each element : O(N * 32) = O(N)
 *   Total                              : O(N)
 *
 * SPACE COMPLEXITY:
 *   O(N * 32) for trie nodes
 *
 * INTUITION (How to think about this):
 *   - Brute force is O(N^2). We want O(N log maxVal).
 *   - For each element x (already in trie), query: "how many numbers y in the
 *     trie give x XOR y < K?"
 *   - Process bits from MSB to LSB. At each bit position i:
 *     Let xBit = i-th bit of x, kBit = i-th bit of K.
 *     Case 1: kBit = 1.
 *       - If we take the opposite of xBit (making XOR bit = 1 = kBit),
 *         then the XOR at this bit equals kBit. We need lower bits to make
 *         XOR < K, so continue down that path.
 *       - BUT if we take the SAME as xBit (making XOR bit = 0 < kBit),
 *         then XOR is already less than K for ALL numbers reachable from
 *         this subtree (since this bit is 0 < 1). Add count of that subtree.
 *     Case 2: kBit = 0.
 *       - We MUST take the same as xBit (making XOR bit = 0 = kBit), otherwise
 *         XOR bit = 1 > kBit = 0, which makes XOR > K immediately.
 *       - Continue down same-bit path.
 *   - This greedy bit-by-bit traversal counts exactly the valid pairs.
 */

#include <bits/stdc++.h>
using namespace std;

const int BITS = 30;

struct TrieNode {
    TrieNode* children[2];
    int cnt; // count of numbers in this subtree
    TrieNode() {
        children[0] = nullptr;
        children[1] = nullptr;
        cnt = 0;
    }
};

TrieNode* root;

void insert(int num) {
    TrieNode* node = root;
    node->cnt++;
    for (int i = BITS; i >= 0; i--) {
        int bit = (num >> i) & 1;
        if (node->children[bit] == nullptr) {
            node->children[bit] = new TrieNode();
        }
        node = node->children[bit];
        node->cnt++;
    }
}

// Count numbers already in trie that give XOR with num < K
long long countLessThanK(int num, int K) {
    TrieNode* node = root;
    long long result = 0;

    for (int i = BITS; i >= 0; i--) {
        int xBit = (num >> i) & 1;
        int kBit = (K >> i) & 1;

        if (kBit == 1) {
            // Taking same bit (XOR bit = 0 < 1 = kBit): all in this subtree are valid
            if (node->children[xBit] != nullptr) {
                result += node->children[xBit]->cnt;
            }
            // Continue with opposite bit path (XOR bit = 1 = kBit, still possible)
            int want = 1 - xBit;
            if (node->children[want] == nullptr) break;
            node = node->children[want];
        } else {
            // kBit == 0: we must take same bit to keep XOR bit = 0
            // Taking opposite would give XOR bit = 1 > 0 = kBit -> all invalid
            int want = xBit; // same bit -> XOR bit = 0
            if (node->children[want] == nullptr) break;
            node = node->children[want];
        }
    }

    return result;
}

long long countPairsXORLessThanK(vector<int>& arr, int K) {
    int n = arr.size();
    root = new TrieNode();
    long long total = 0;

    for (int i = 0; i < n; i++) {
        // Count pairs with arr[i] using all previously inserted elements
        total += countLessThanK(arr[i], K);
        insert(arr[i]);
    }

    return total;
}

int main() {
    vector<int> arr1 = {1, 2, 3, 4, 5};
    int K1 = 4;
    cout << "Array: 1 2 3 4 5, K = " << K1 << "\n";
    cout << "Pairs with XOR < K: " << countPairsXORLessThanK(arr1, K1) << "\n\n"; // 4

    root = new TrieNode();
    vector<int> arr2 = {0, 1, 2, 3};
    int K2 = 2;
    cout << "Array: 0 1 2 3, K = " << K2 << "\n";
    cout << "Pairs with XOR < K: " << countPairsXORLessThanK(arr2, K2) << "\n\n"; // 2

    root = new TrieNode();
    vector<int> arr3 = {5, 10, 15, 20};
    int K3 = 10;
    cout << "Array: 5 10 15 20, K = " << K3 << "\n";
    cout << "Pairs with XOR < K: " << countPairsXORLessThanK(arr3, K3) << "\n"; // verify manually

    return 0;
}
