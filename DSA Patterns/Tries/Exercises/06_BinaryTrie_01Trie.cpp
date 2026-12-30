/*
 * QUESTION:
 * Implement a Binary (0/1) Trie that stores integers bit by bit (from MSB to LSB).
 * Use it to:
 *   (a) Insert an integer into the binary trie.
 *   (b) Find the maximum XOR of a given number with any number already in the trie.
 *
 * Given an array arr[], for each element find the maximum XOR it can form
 * with any previous element (including itself after insertion).
 *
 * Example:
 *   arr = {3, 10, 5, 25, 2, 8}
 *   Expected maximum XOR pairs:
 *   After inserting all: max XOR pair = 25 XOR 5 = 28 (binary: 11001 XOR 00101 = 11100)
 *
 * TIME COMPLEXITY:
 *   Insert       : O(32)  = O(1)  (fixed 32 bits per integer)
 *   Query MaxXOR : O(32)  = O(1)
 *   Overall      : O(N)   for N elements
 *
 * SPACE COMPLEXITY:
 *   O(N * 32)  = O(N) nodes in the trie
 *
 * INTUITION (How to think about this):
 *   - XOR is maximized when bits are OPPOSITE (1 XOR 0 = 1, 0 XOR 1 = 1).
 *   - Idea: For each bit of the query number (from MSB = bit 31 down to bit 0),
 *     try to go to the OPPOSITE bit in the trie. If opposite child exists,
 *     take it (contributes 1 to this bit of the XOR result). Otherwise, take
 *     same bit (contributes 0).
 *   - Storing integers bit by bit (MSB first) in a trie means:
 *     each root-to-leaf path represents one 32-bit integer.
 *   - This greedy approach works because higher bits contribute more to the
 *     total XOR value, so we greedily maximize from the most significant bit.
 */

#include <bits/stdc++.h>
using namespace std;

const int BITS = 30; // sufficient for numbers up to 10^9

struct TrieNode
{
    TrieNode *children[2];
    TrieNode()
    {
        children[0] = nullptr;
        children[1] = nullptr;
    }
};

class BinaryTrie
{
public:
    TrieNode *root;

    BinaryTrie()
    {
        root = new TrieNode();
    }

    void insert(int num)
    {
        TrieNode *node = root;
        for (int i = BITS; i >= 0; i--)
        {
            int bit = (num >> i) & 1; // extract i-th bit (0 or 1)
            if (node->children[bit] == nullptr)
            {
                node->children[bit] = new TrieNode();
            }
            node = node->children[bit];
        }
    }

    // Returns maximum XOR of num with any number in the trie
    int maxXOR(int num)
    {
        TrieNode *node = root;
        int result = 0;
        for (int i = BITS; i >= 0; i--)
        {
            int bit = (num >> i) & 1;
            int want = 1 - bit; // we want the opposite bit to maximize XOR
            if (node->children[want] != nullptr)
            {
                result |= (1 << i); // this bit of XOR is 1
                node = node->children[want];
            }
            else
            {
                // opposite not available; take same bit (XOR bit = 0)
                node = node->children[bit];
            }
        }
        return result;
    }
};

int main()
{
    vector<int> arr = {3, 10, 5, 25, 2, 8};
    int n = arr.size();

    BinaryTrie bt;
    int maxResult = 0;

    for (int i = 0; i < n; i++)
    {
        bt.insert(arr[i]);
        int xorVal = bt.maxXOR(arr[i]);
        maxResult = max(maxResult, xorVal);
        cout << "arr[" << i << "] = " << arr[i]
             << "  max XOR with previous elements = " << xorVal << "\n";
    }

    cout << "\nOverall Maximum XOR = " << maxResult << "\n"; // 28

    // Demonstrate: 25 XOR 5 = 28
    cout << "Verify: 25 XOR 5 = " << (25 ^ 5) << "\n";

    return 0;
}
