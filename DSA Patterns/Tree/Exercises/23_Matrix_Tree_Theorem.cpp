#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ============================================================================
// 23. MATRIX TREE THEOREM (KIRCHHOFF'S THEOREM)
// ============================================================================
/*
INTUITION:
  The NUMBER OF SPANNING TREES of a graph G equals any cofactor of the
  LAPLACIAN MATRIX L = D - A, where:
    D = degree matrix (diagonal: D[i][i] = degree of node i)
    A = adjacency matrix

  ALGORITHM:
    Build L. Remove one row and one column (say row n-1 and column n-1).
    Compute the DETERMINANT of the resulting (n-1) × (n-1) matrix.
    That determinant = number of spanning trees.

  GAUSSIAN ELIMINATION over integers (or modular arithmetic for large results):
  Compute det using row operations. For exact large values, use modular arithmetic.

  EXAMPLE: a complete graph K₄ has 4^(4-2) = 16 spanning trees.
  Matrix Tree Theorem verifies this algebraically.

  WHY THIS WORKS? The Matrix-Tree Theorem is proven via the
  Cauchy-Binet formula and properties of graph Laplacians.
  Each nonzero term in the Leibniz expansion of the cofactor corresponds
  to exactly one spanning tree.

  Think: the Laplacian encodes all structural information of the graph.
  Its cofactors "count" spanning trees through a beautiful algebraic identity.
*/
ll determinant(vector<vector<ll>> mat) {
    int n = mat.size();
    ll det = 1;
    const ll MOD = 1e9 + 7;

    for (int i = 0; i < n; i++) {
        int pivot = -1;
        for (int j = i; j < n; j++) if (mat[j][i] != 0) { pivot = j; break; }
        if (pivot == -1) return 0; // singular matrix
        if (pivot != i) { swap(mat[i], mat[pivot]); det = (MOD - det) % MOD; }
        det = det * mat[i][i] % MOD;
        // Modular inverse for division
        // Use Fermat's little theorem: inv = mat[i][i]^(MOD-2) % MOD
        ll inv = 1, base = mat[i][i], exp = MOD - 2;
        while (exp > 0) {
            if (exp & 1) inv = inv * base % MOD;
            base = base * base % MOD; exp >>= 1;
        }
        for (int j = i+1; j < n; j++) {
            ll factor = mat[j][i] * inv % MOD;
            for (int k = i; k < n; k++)
                mat[j][k] = (mat[j][k] - factor * mat[i][k] % MOD + MOD) % MOD;
        }
    }
    return det;
}

ll countSpanningTrees(int n, vector<pair<int,int>>& edges) {
    const ll MOD = 1e9 + 7;
    vector<vector<ll>> L(n, vector<ll>(n, 0));
    for (auto& [u, v] : edges) {
        L[u][u]++; L[v][v]++;
        L[u][v]--; L[v][u]--;
    }
    // Remove last row and column (cofactor)
    vector<vector<ll>> cofactor(n-1, vector<ll>(n-1));
    for (int i = 0; i < n-1; i++)
        for (int j = 0; j < n-1; j++)
            cofactor[i][j] = ((L[i][j] % MOD) + MOD) % MOD;
    return determinant(cofactor);
}
/*
  TC: O(n³)  — Gaussian elimination on (n-1)×(n-1) matrix
  SC: O(n²)  — Laplacian matrix
*/

int main() {
    cout << "===== 23. MATRIX TREE THEOREM =====\n";
    int mtn=4;
    vector<pair<int,int>> mtEdges={{0,1},{0,2},{0,3},{1,2},{1,3},{2,3}}; // K4
    cout << "Spanning trees of K4: " << countSpanningTrees(mtn,mtEdges) << "\n"; // 16
    return 0;
}
