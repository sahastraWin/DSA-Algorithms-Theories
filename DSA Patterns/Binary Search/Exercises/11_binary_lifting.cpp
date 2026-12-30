/*
=============================================================================
  BINARY LIFTING (Sparse Table for Ancestor Jumps)
=============================================================================
  INTUITION:
  In a tree with n nodes, to find the k-th ancestor of node u,
  naively we walk up k steps: O(k) = O(n) worst case.

  Binary Lifting precomputes:
    up[v][j] = 2^j-th ancestor of node v  (j = 0, 1, 2, ..., log n)
    up[v][0] = direct parent of v
    up[v][j] = up[up[v][j-1]][j-1]  (jump 2^(j-1) then another 2^(j-1))

  To find k-th ancestor: decompose k in BINARY.
    For each set bit j in k: jump from cur to up[cur][j].
    This is just O(log k) jumps.

  Think: instead of climbing one step at a time, use "express elevators"
  for powers of 2. To go up 13 floors = 8 + 4 + 1 floors: 3 jumps instead of 13.

  Preprocess: TC: O(n log n), SC: O(n log n)
  Query:      TC: O(log n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

const int LOG = 17; // 2^17 > 10^5

struct BinaryLifting {
    int n;
    vector<vector<int>> up; // up[v][j] = 2^j-th ancestor of v
    vector<int> depth;

    BinaryLifting(int n, vector<int>& parent)
        : n(n), up(n, vector<int>(LOG, 0)), depth(n, 0) {
        for (int v = 0; v < n; v++) up[v][0] = parent[v];
        // Build table
        for (int j = 1; j < LOG; j++)
            for (int v = 0; v < n; v++)
                up[v][j] = up[up[v][j - 1]][j - 1];
    }

    // k-th ancestor of v (0-indexed nodes)
    int kthAncestor(int v, int k) {
        for (int j = 0; j < LOG; j++)
            if ((k >> j) & 1) // if j-th bit of k is set
                v = up[v][j];
        return v;
    }

    // Count ancestors of v (depth of v assuming root has depth 0)
    int getDepth(int v) {
        return depth[v];
    }
};

int main() {
    /*
      Tree structure:
              0
             / \
            1   2
           / \   \
          3   4   5
         /
        6
    */
    // parent[i] = parent of node i (root 0 is its own parent)
    vector<int> parent = {0, 0, 0, 1, 1, 2, 3};
    int n = parent.size();

    BinaryLifting bl(n, parent);

    cout << "Tree: 0 is root\n";
    cout << "  0's children: 1, 2\n";
    cout << "  1's children: 3, 4\n";
    cout << "  2's children: 5\n";
    cout << "  3's children: 6\n\n";

    cout << "k-th Ancestor Queries:\n";
    cout << "1st ancestor of 4: " << bl.kthAncestor(4, 1) << "\n"; // 1
    cout << "2nd ancestor of 4: " << bl.kthAncestor(4, 2) << "\n"; // 0
    cout << "1st ancestor of 6: " << bl.kthAncestor(6, 1) << "\n"; // 3
    cout << "2nd ancestor of 6: " << bl.kthAncestor(6, 2) << "\n"; // 1
    cout << "3rd ancestor of 6: " << bl.kthAncestor(6, 3) << "\n"; // 0
    cout << "1st ancestor of 5: " << bl.kthAncestor(5, 1) << "\n"; // 2
    cout << "2nd ancestor of 5: " << bl.kthAncestor(5, 2) << "\n"; // 0

    return 0;
}
