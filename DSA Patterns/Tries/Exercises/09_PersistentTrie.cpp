/*
 * QUESTION:
 * Implement a Persistent Binary Trie (0/1 Trie) that supports versioning.
 * After each insertion of an integer, a new "version" of the trie is created.
 * Older versions remain unchanged (path copying / functional persistence).
 *
 * Given an array arr[], for each query (l, r, x):
 *   Find the maximum XOR of x with any element arr[i] where l <= i <= r.
 *
 * Input:
 *   arr = {1, 5, 7, 3, 4}
 *   Queries: (0, 2, 6) -> max XOR of 6 with arr[0..2] = {1,5,7} -> 6^1=7, 6^5=3, 6^7=1 -> 7
 *            (1, 4, 3) -> max XOR of 3 with arr[1..4] = {5,7,3,4} -> 3^5=6, 3^7=4, 3^3=0, 3^4=7 -> 7
 *
 * TIME COMPLEXITY:
 *   Build (N insertions) : O(N * 32)
 *   Each Query           : O(32)
 *
 * SPACE COMPLEXITY:
 *   O(N * 32) nodes (each insertion creates at most 32 new nodes via path copying)
 *
 * INTUITION (How to think about this):
 *   - In a normal trie, insertion MODIFIES existing nodes. This destroys history.
 *   - In a PERSISTENT trie, when inserting a new number, we only create NEW nodes
 *     for the path we traverse (path copying). Unchanged subtrees are SHARED
 *     between versions. Each version has its own root pointer.
 *   - root[0] = empty trie (null).
 *     root[i] = trie after inserting arr[0..i-1].
 *   - To query arr[l..r]: use root[r+1] for "upper limit" and root[l] as
 *     "lower limit". At each bit, count of 1s in [l..r] on the opposite-bit
 *     child = (count in root[r+1]) - (count in root[l]).
 *   - This range-version query is the key power of persistent tries.
 *   - Think of it like persistent segment trees but for tries.
 */

#include <bits/stdc++.h>
using namespace std;

const int BITS = 30;
const int MAXNODES = 3000005; // N * 32 nodes max

int ch[MAXNODES][2]; // children[node][bit]
int cnt[MAXNODES];   // count of numbers passing through this node
int nodeCount = 1;   // 0 = null node

int newNode() {
    ch[nodeCount][0] = ch[nodeCount][1] = 0;
    cnt[nodeCount] = 0;
    return nodeCount++;
}

// Insert num into trie, copying path from previous version root `prev`
// Returns new root
int insert(int prev, int num) {
    int cur = newNode();
    int root = cur;
    for (int i = BITS; i >= 0; i--) {
        int bit = (num >> i) & 1;
        // Copy the other child from previous version (sharing)
        ch[cur][1 - bit] = ch[prev][1 - bit];
        // Create new node for the bit we're traversing
        ch[cur][bit] = newNode();
        cnt[ch[cur][bit]] = cnt[ch[prev][bit]] + 1;
        cur = ch[cur][bit];
        prev = ch[prev][bit];
    }
    return root;
}

// Query max XOR of `num` with any number in trie version [vl, vr]
// vl = root[l], vr = root[r+1]
int queryMaxXOR(int vl, int vr, int num) {
    int result = 0;
    for (int i = BITS; i >= 0; i--) {
        int bit = (num >> i) & 1;
        int want = 1 - bit; // opposite
        // Count of numbers with bit=want in [l..r]
        int countInRange = cnt[ch[vr][want]] - cnt[ch[vl][want]];
        if (countInRange > 0) {
            result |= (1 << i);
            vl = ch[vl][want];
            vr = ch[vr][want];
        } else {
            vl = ch[vl][bit];
            vr = ch[vr][bit];
        }
    }
    return result;
}

int main() {
    vector<int> arr = {1, 5, 7, 3, 4};
    int n = arr.size();

    // Initialize
    ch[0][0] = ch[0][1] = 0;
    cnt[0] = 0;
    nodeCount = 1;

    vector<int> roots(n + 1);
    roots[0] = 0; // empty trie

    for (int i = 0; i < n; i++) {
        roots[i + 1] = insert(roots[i], arr[i]);
    }

    // Queries: (l, r, x) -> max XOR of x with arr[l..r]
    // Using 0-based indexing
    vector<tuple<int,int,int>> queries = {{0,2,6}, {1,4,3}, {0,4,5}};

    for (int i = 0; i < (int)queries.size(); i++) {
        int l = get<0>(queries[i]);
        int r = get<1>(queries[i]);
        int x = get<2>(queries[i]);
        // Version l gives trie with arr[0..l-1], version r+1 gives arr[0..r]
        // The difference captures arr[l..r]
        int ans = queryMaxXOR(roots[l], roots[r + 1], x);
        cout << "Query (l=" << l << ", r=" << r << ", x=" << x << "): "
             << "Max XOR = " << ans << "\n";
    }

    return 0;
}
