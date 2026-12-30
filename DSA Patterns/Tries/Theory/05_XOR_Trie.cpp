/*
 * XOR Trie - For Maximum XOR Problems
 * Theory code from the "Tries" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

struct XORTrie {
    struct TrieNode {
        TrieNode* children[2];   // 0 and 1 only
        TrieNode() : children{nullptr, nullptr} {}
    };

    TrieNode* root = new TrieNode();
    int BITS = 30;   // for numbers up to 2^30

    // ─────────────────────────────────────────────
    // INSERT number as binary path (MSB first)
    // ─────────────────────────────────────────────
    void insert(int num) {
        TrieNode* curr = root;
        for (int i = BITS; i >= 0; i--) {
            int bit = (num >> i) & 1;
            if (!curr->children[bit])
                curr->children[bit] = new TrieNode();
            curr = curr->children[bit];
        }
    }

    // ─────────────────────────────────────────────
    // QUERY maximum XOR of num with any number in Trie
    // ─────────────────────────────────────────────
    int maxXOR(int num) {
        TrieNode* curr = root;
        int result = 0;

        for (int i = BITS; i >= 0; i--) {
            int bit = (num >> i) & 1;
            int want = 1 - bit;           // opposite bit gives XOR = 1

            if (curr->children[want]) {
                result |= (1 << i);       // this bit of XOR is 1
                curr = curr->children[want];
            } else {
                // Opposite not available — take same bit (XOR = 0)
                curr = curr->children[bit];
            }
        }

        return result;
    }
};

// Maximum XOR of two numbers in array:
int findMaximumXOR(vector<int>& nums) {
    XORTrie trie;
    for (int x : nums) trie.insert(x);

    int maxVal = 0;
    for (int x : nums)
        maxVal = max(maxVal, trie.maxXOR(x));

    return maxVal;
}
// nums = [3, 10, 5, 25, 2, 8]
// Max XOR = 25 XOR 5 = 28 ✅

int main() {
    vector<int> a = {3, 10, 5, 25, 2, 8};
    assert(findMaximumXOR(a) == 28);
    cout << "XOR Trie: all checks passed\n";
    return 0;
}
