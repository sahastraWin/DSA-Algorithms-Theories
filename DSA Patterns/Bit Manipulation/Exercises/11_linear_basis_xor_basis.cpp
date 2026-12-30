/*
=============================================================================
  LINEAR BASIS (XOR Basis / Gaussian Elimination over GF(2))
=============================================================================
  INTUITION:
  A LINEAR BASIS is a minimal set of numbers that can "reach" (via XOR)
  any number achievable by XORing a subset of the original array.

  It's Gaussian elimination over GF(2) (the field with just 0 and 1).

  ALGORITHM (insert x):
    For each bit from high (63) to low (0):
      If x's highest bit is i:
        If basis[i] is empty → place x there. Done.
        Else → XOR x with basis[i] to eliminate bit i from x. Continue.
    If x becomes 0 → already representable, don't insert.

  KEY PROPERTIES:
    - Maximum XOR of any subset: greedily XOR all basis elements from high to low.
    - Minimum XOR of any non-empty subset: smallest element in basis.
    - Size of XOR space = 2^(basis size).
    - Check if a number is representable.

  Think: each basis element "controls" one bit (its highest bit).
  XOR-ing basis elements is like choosing rows in an echelon matrix.

  Insert: TC: O(64) = O(log maxVal), SC: O(64) for basis
  maxXOR: TC: O(64), SC: O(1)
  Total for n elements: TC: O(n log maxVal), SC: O(log maxVal)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct LinearBasis {
    vector<ll> basis;
    int sz;
    LinearBasis() : basis(64, 0LL), sz(0) {}

    // Insert x into the basis. Returns true if x was independent.
    bool insert(ll x) {
        for (int i = 63; i >= 0; i--) {
            if (!((x >> i) & 1)) continue;   // bit i not set in x
            if (!basis[i]) {
                basis[i] = x;
                sz++;
                return true;
            }
            x ^= basis[i]; // eliminate bit i from x
        }
        return false; // x is already representable (became 0)
    }

    // Maximum XOR value achievable from any subset
    ll maxXOR() {
        ll result = 0;
        for (int i = 63; i >= 0; i--)
            result = max(result, result ^ basis[i]);
        return result;
    }

    // Minimum non-zero XOR value achievable
    ll minXOR() {
        for (int i = 0; i < 64; i++)
            if (basis[i]) return basis[i];
        return 0;
    }

    // Check if x can be represented as XOR of some subset
    bool isRepresentable(ll x) {
        for (int i = 63; i >= 0; i--) {
            if (!((x >> i) & 1)) continue;
            if (!basis[i]) return false;
            x ^= basis[i];
        }
        return true; // x became 0 → representable
    }

    // Maximum XOR of any subset when XOR'd with external value q
    ll maxXORWithValue(ll q) {
        for (int i = 63; i >= 0; i--)
            q = max(q, q ^ basis[i]);
        return q;
    }

    // Number of distinct XOR values achievable
    ll countDistinct() {
        return 1LL << sz;
    }

    // Get the reduced basis (each basis element has its pivot bit in reduced form)
    void reduce() {
        for (int i = 63; i >= 0; i--) {
            if (!basis[i]) continue;
            for (int j = i + 1; j < 64; j++)
                if (basis[j] && ((basis[j] >> i) & 1))
                    basis[j] ^= basis[i];
        }
    }

    void print() {
        cout << "Basis (non-zero entries):\n";
        for (int i = 63; i >= 0; i--)
            if (basis[i]) cout << "  bit " << i << ": " << basis[i]
                               << " (" << bitset<8>(basis[i]) << ")\n";
    }
};

int main() {
    cout << "===== Insert and Max XOR =====\n";
    LinearBasis lb;
    for (int v : {3, 5, 6, 7, 9}) {
        bool independent = lb.insert(v);
        cout << "Insert " << v << " → "
             << (independent ? "new basis element" : "linearly dependent") << "\n";
    }
    lb.print();
    cout << "Max XOR from {3,5,6,7,9}: " << lb.maxXOR() << "\n"; // 15
    cout << "Distinct XOR values: " << lb.countDistinct() << "\n";

    cout << "\n===== Representability =====\n";
    for (int x : {0, 1, 2, 3, 7, 12, 15, 16}) {
        cout << x << " representable: "
             << (lb.isRepresentable(x) ? "YES" : "NO") << "\n";
    }

    cout << "\n===== Min XOR =====\n";
    LinearBasis lb2;
    for (int v : {6, 5, 3}) lb2.insert(v);
    cout << "Elements {6,5,3}: min XOR = " << lb2.minXOR() << "\n";

    cout << "\n===== Max XOR with External Value =====\n";
    LinearBasis lb3;
    for (int v : {1, 2, 4}) lb3.insert(v);
    ll q = 3;
    cout << "Max XOR of subset XOR'd with " << q << " = "
         << lb3.maxXORWithValue(q) << "\n";

    cout << "\n===== Two Separate Bases — Merge =====\n";
    LinearBasis base1, base2;
    for (int v : {3, 5}) base1.insert(v);
    for (int v : {6, 9}) base2.insert(v);
    // Merge base2 into base1
    for (int i = 63; i >= 0; i--)
        if (base2.basis[i]) base1.insert(base2.basis[i]);
    cout << "Merged max XOR: " << base1.maxXOR() << "\n";

    return 0;
}
