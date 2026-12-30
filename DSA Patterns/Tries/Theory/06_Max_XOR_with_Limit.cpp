/*
 * Maximum XOR with Elements from Array (Query-based)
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

// For each query (xi, mi), find max XOR of xi with any array element ≤ mi

vector<int> maximizeXOR(vector<int>& nums, vector<vector<int>>& queries) {
    sort(nums.begin(), nums.end());

    // Sort queries by mi (offline processing)
    int q = queries.size();
    vector<int> idx(q);
    iota(idx.begin(), idx.end(), 0);
    sort(idx.begin(), idx.end(), [&](int a, int b) {
        return queries[a][1] < queries[b][1];
    });

    XORTrie trie;
    vector<int> result(q);
    int ni = 0;

    for (int i : idx) {
        int xi = queries[i][0], mi = queries[i][1];

        // Insert all nums ≤ mi
        while (ni < (int)nums.size() && nums[ni] <= mi) {
            trie.insert(nums[ni]);
            ni++;
        }

        if (ni == 0)
            result[i] = -1;      // no valid number ≤ mi
        else
            result[i] = trie.maxXOR(xi);
    }

    return result;
}

int main() {
    vector<int> a = {0, 1, 2, 3, 4};
    vector<vector<int>> q = {{3, 1}, {1, 3}, {5, 6}}, q2 = {{7, -1}};
    assert((maximizeXOR(a, q) == vector<int>{3, 3, 7}));
    assert((maximizeXOR(a, q2) == vector<int>{-1}));
    cout << "Maximum XOR with Elements from Array (Query-based): all checks passed\n";
    return 0;
}
