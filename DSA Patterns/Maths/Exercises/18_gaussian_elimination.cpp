/*
=============================================================================
  GAUSSIAN ELIMINATION + XOR BASIS
=============================================================================
  INTUITION:
  Solve a system of linear equations Ax = b, or find rank/determinant.

  Algorithm (Row Reduction to Row Echelon Form):
    For each column (pivot position):
      1. Find the row with the largest absolute value in this column (partial pivoting).
      2. Swap it to the current pivot row.
      3. Divide the pivot row by the pivot value (make pivot = 1).
      4. Subtract multiples of pivot row from all other rows to zero out this column.
    After processing all columns: read off x from the augmented matrix.

  XOR GAUSSIAN ELIMINATION (basis of XOR linear space):
    Same idea but over GF(2) (integers mod 2).
    Each number's binary representation is a vector in GF(2)^k.
    A "basis" is a maximal linearly independent set over XOR.

  Uses for XOR Basis:
    - Maximum XOR of any subset
    - Check if a number is XOR-reachable from a set
    - Count distinct XOR values achievable

  Think: systematically eliminate variables one by one using row operations.
  Over GF(2), the only operation is XOR (addition mod 2 with no carry).

  Gaussian Elimination: TC: O(n^3), SC: O(n^2)
  XOR Basis insert:     TC: O(log(maxVal)), SC: O(log(maxVal))
  XOR maxXOR:           TC: O(log(maxVal)), SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// =============================================================================
// GAUSSIAN ELIMINATION (real-valued)
// =============================================================================

const double EPS = 1e-9;

// Solve Ax = b. Returns solution vector, or {} if no unique solution.
// Also computes rank and determinant as side effects.
struct GaussianResult {
    vector<double> x;
    int rank;
    double det;
    bool unique;
};

GaussianResult gaussianElimination(vector<vector<double>> A, vector<double> b) {
    int n = A.size();
    for (int i = 0; i < n; i++) A[i].push_back(b[i]);

    int rank = 0;
    double det = 1.0;
    vector<int> pivot_col(n, -1);

    for (int col = 0, row = 0; col < n && row < n; col++) {
        // Partial pivoting
        int piv = row;
        for (int i = row + 1; i < n; i++)
            if (abs(A[i][col]) > abs(A[piv][col])) piv = i;
        if (abs(A[piv][col]) < EPS) { det = 0; continue; }

        if (piv != row) { swap(A[row], A[piv]); det = -det; }
        det *= A[row][col];
        pivot_col[row] = col;

        // Scale pivot row
        double div = A[row][col];
        for (int j = col; j <= n; j++) A[row][j] /= div;

        // Eliminate all other rows
        for (int i = 0; i < n; i++) {
            if (i == row || abs(A[i][col]) < EPS) continue;
            double factor = A[i][col];
            for (int j = col; j <= n; j++)
                A[i][j] -= factor * A[row][j];
        }
        row++;
        rank++;
    }

    // Check consistency and read solution
    bool unique = (rank == n);
    vector<double> x(n, 0);
    for (int i = 0; i < rank; i++)
        if (pivot_col[i] != -1)
            x[pivot_col[i]] = A[i][n];

    return {x, rank, det, unique};
}

// =============================================================================
// GAUSSIAN ELIMINATION mod p (integer modular)
// =============================================================================

ll power(ll base, ll exp, ll mod) {
    ll r = 1; base %= mod;
    while (exp > 0) {
        if (exp & 1) r = r * base % mod;
        base = base * base % mod; exp >>= 1;
    }
    return r;
}

// Solve Ax ≡ b (mod p), p prime. Returns solution or {} if none.
vector<ll> gaussianMod(vector<vector<ll>> A, vector<ll> b, ll p) {
    int n = A.size();
    for (int i = 0; i < n; i++) A[i].push_back(b[i]);
    vector<int> pivot_col(n, -1);
    int rank = 0;

    for (int col = 0, row = 0; col < n && row < n; col++) {
        // Find non-zero pivot
        int piv = -1;
        for (int i = row; i < n; i++) if (A[i][col] != 0) { piv = i; break; }
        if (piv == -1) continue;
        swap(A[row], A[piv]);
        pivot_col[row] = col;

        ll inv = power(A[row][col], p - 2, p);
        for (int j = col; j <= n; j++) A[row][j] = A[row][j] * inv % p;

        for (int i = 0; i < n; i++) {
            if (i == row || A[i][col] == 0) continue;
            ll f = A[i][col];
            for (int j = col; j <= n; j++)
                A[i][j] = (A[i][j] - f * A[row][j] % p + p) % p;
        }
        row++; rank++;
    }

    if (rank < n) return {}; // no unique solution
    vector<ll> x(n, 0);
    for (int i = 0; i < n; i++) if (pivot_col[i] != -1) x[pivot_col[i]] = A[i][n];
    return x;
}

// =============================================================================
// XOR BASIS (Gaussian Elimination over GF(2))
// =============================================================================

struct XORBasis {
    vector<ll> basis;   // reduced basis (highest bit per entry distinct)
    int sz = 0;

    // Insert x into the basis
    void insert(ll x) {
        for (ll b : basis) x = min(x, x ^ b);
        if (x) { basis.push_back(x); sz++; }
    }

    // Maximum XOR achievable using any subset of inserted numbers
    ll maxXOR() {
        ll result = 0;
        for (int i = (int)basis.size() - 1; i >= 0; i--)
            result = max(result, result ^ basis[i]);
        return result;
    }

    // Minimum XOR achievable (non-zero if 0 is not in span, else 0)
    ll minXOR() {
        if (basis.empty()) return 0;
        return basis[0]; // smallest basis element
    }

    // Check if x is representable as XOR of some subset
    bool canRepresent(ll x) {
        for (ll b : basis) x = min(x, x ^ b);
        return x == 0;
    }

    // Count distinct XOR values achievable = 2^(basis size)
    ll countDistinct() {
        return 1LL << sz;
    }

    // Find k-th smallest XOR (0-indexed, including 0)
    // Requires fully reduced basis (each bit position unique)
    ll kthSmallest(ll k) {
        // First reduce basis to be fully reduced
        vector<ll> b = basis;
        sort(b.begin(), b.end());
        for (int i = 0; i < (int)b.size(); i++)
            for (int j = i + 1; j < (int)b.size(); j++)
                b[j] = min(b[j], b[j] ^ b[i]);
        ll result = 0;
        for (int i = 0; i < (int)b.size(); i++)
            if ((k >> i) & 1) result ^= b[i];
        return result;
    }
};

int main() {
    cout << "===== Gaussian Elimination (Real) =====\n";
    // 2x + y = 5, x + 3y = 10 → x=1, y=3
    {
        vector<vector<double>> A = {{2,1},{1,3}};
        vector<double> b = {5, 10};
        auto res = gaussianElimination(A, b);
        cout << fixed << setprecision(2);
        cout << "2x + y = 5, x + 3y = 10\n";
        cout << "x=" << res.x[0] << ", y=" << res.x[1]
             << " (det=" << res.det << ")\n"; // x=1, y=3
    }
    {
        // 3x3 system
        vector<vector<double>> A = {{1,2,1},{3,8,1},{0,4,1}};
        vector<double> b = {2, 12, 2};
        auto res = gaussianElimination(A, b);
        cout << "\n3x3 system solution: x=" << res.x[0]
             << ", y=" << res.x[1] << ", z=" << res.x[2] << "\n";
    }

    cout << "\n===== Gaussian Elimination mod p =====\n";
    // x + 2y ≡ 3 (mod 7), 3x + y ≡ 4 (mod 7)
    {
        vector<vector<ll>> A = {{1,2},{3,1}};
        vector<ll> b = {3, 4};
        auto sol = gaussianMod(A, b, 7);
        cout << "x + 2y ≡ 3 (mod 7), 3x + y ≡ 4 (mod 7)\n";
        if (!sol.empty())
            cout << "x=" << sol[0] << ", y=" << sol[1] << "\n"; // x=5, y=6
    }

    cout << "\n===== XOR Basis =====\n";
    XORBasis xb;
    for (int v : {3, 5, 6, 7}) xb.insert(v);
    cout << "Inserted: 3 5 6 7\n";
    cout << "Basis size: " << xb.sz << "\n";
    cout << "Max XOR: " << xb.maxXOR() << "\n";         // 7
    cout << "Distinct values: " << xb.countDistinct() << "\n"; // 8
    cout << "Can represent 4: " << (xb.canRepresent(4) ? "Yes":"No") << "\n";
    cout << "Can represent 8: " << (xb.canRepresent(8) ? "Yes":"No") << "\n";

    cout << "\n===== XOR Basis — Max XOR with one external value =====\n";
    // Max XOR of any subset XOR'd with external value q
    ll q = 10;
    ll maxWithQ = q;
    for (int i = (int)xb.basis.size()-1; i >= 0; i--)
        maxWithQ = max(maxWithQ, maxWithQ ^ xb.basis[i]);
    cout << "Max XOR of subset XOR'd with " << q << " = " << maxWithQ << "\n";

    cout << "\n===== Enumerate Distinct XOR Values =====\n";
    XORBasis xb2;
    for (int v : {1, 2, 3}) xb2.insert(v);
    cout << "Inserted: 1 2 3 (basis size=" << xb2.sz << ")\n";
    cout << "All " << xb2.countDistinct() << " distinct XOR values: ";
    for (ll k = 0; k < xb2.countDistinct(); k++)
        cout << xb2.kthSmallest(k) << " ";
    cout << "\n";

    return 0;
}
