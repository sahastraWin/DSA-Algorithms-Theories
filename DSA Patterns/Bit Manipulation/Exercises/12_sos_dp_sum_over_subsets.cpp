/*
=============================================================================
  SOS DP — Sum Over Subsets (Zeta / Möbius Transform on Subsets)
=============================================================================
  INTUITION:
  Given function g on all 2^n bitmasks, compute for each mask:
    f[mask] = sum of g[sub] for all submasks 'sub' of 'mask'.

  NAIVE: for each mask, iterate all submasks → O(3^n).
  SOS DP does the same in O(n * 2^n)!

  ALGORITHM:
    Start with f = g.
    For each bit position i from 0 to n-1:
      For each mask with bit i SET:
        f[mask] += f[mask ^ (1<<i)]   (add contribution without bit i)

  This is the "zeta transform" over the subset lattice.

  INTUITION of the DP:
    Think of an n-dimensional hypercube. For each dimension (bit),
    propagate values from "lower" corners to "higher" corners.
    After n dimensions, each cell has accumulated all 2^n contributions
    from its submasks.

  Reverse (Möbius transform): recover g from f using alternating signs.

  Applications:
    - Maximum/minimum over subsets (replace sum with max/min).
    - Subset convolution.
    - Counting sets satisfying some property.

  TC: O(n * 2^n)
  SC: O(2^n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// f[mask] = sum of g[sub] for all sub ⊆ mask
vector<int> sosDPSum(vector<int>& g, int n) {
    vector<int> f = g;
    for (int i = 0; i < n; i++) {
        for (int mask = 0; mask < (1 << n); mask++) {
            if ((mask >> i) & 1) {               // bit i is set in mask
                f[mask] += f[mask ^ (1 << i)];  // add submasks without bit i
            }
        }
    }
    return f;
}

// f[mask] = max of g[sub] for all sub ⊆ mask
vector<int> sosDPMax(vector<int>& g, int n) {
    vector<int> f = g;
    for (int i = 0; i < n; i++) {
        for (int mask = 0; mask < (1 << n); mask++) {
            if ((mask >> i) & 1) {
                f[mask] = max(f[mask], f[mask ^ (1 << i)]);
            }
        }
    }
    return f;
}

// f[mask] = sum of g[sup] for all sup ⊇ mask  (superset zeta transform)
vector<int> sosDPSumSuperset(vector<int>& g, int n) {
    vector<int> f = g;
    for (int i = 0; i < n; i++) {
        for (int mask = (1<<n)-1; mask >= 0; mask--) {
            if (!((mask >> i) & 1)) {            // bit i NOT set in mask
                f[mask] += f[mask | (1 << i)];  // pull from supersets
            }
        }
    }
    return f;
}

// Inverse SOS (Möbius inversion): recover g from f
vector<int> sosMobiusInverse(vector<int>& f, int n) {
    vector<int> g = f;
    for (int i = 0; i < n; i++) {
        for (int mask = 0; mask < (1 << n); mask++) {
            if ((mask >> i) & 1) {
                g[mask] -= g[mask ^ (1 << i)]; // subtract instead of add
            }
        }
    }
    return g;
}

// Verify SOS by brute force
vector<int> sosBrute(vector<int>& g, int n) {
    int total = 1 << n;
    vector<int> f(total, 0);
    for (int mask = 0; mask < total; mask++) {
        for (int sub = mask; sub > 0; sub = (sub - 1) & mask)
            f[mask] += g[sub];
        f[mask] += g[0];
    }
    return f;
}

int main() {
    int n = 3; // 3 bits → 8 masks (0..7)

    // g[mask] = mask itself (for easy verification)
    vector<int> g(1 << n);
    for (int i = 0; i < (1 << n); i++) g[i] = i;

    cout << "g values: ";
    for (int x : g) cout << x << " "; cout << "\n\n";

    cout << "===== SOS Sum (subset sum) =====\n";
    auto f1 = sosDPSum(g, n);
    auto fb = sosBrute(g, n);
    for (int mask = 0; mask < (1 << n); mask++) {
        cout << "f[" << bitset<3>(mask) << "] = " << f1[mask]
             << (f1[mask] == fb[mask] ? " ✓" : " ✗ (brute=" + to_string(fb[mask]) + ")")
             << "\n";
    }

    cout << "\n===== SOS Max (max over subsets) =====\n";
    vector<int> g2 = {0, 3, 1, 5, 2, 4, 6, 7};
    auto fmax = sosDPMax(g2, n);
    for (int mask = 0; mask < (1 << n); mask++) {
        cout << "maxSub[" << bitset<3>(mask) << "] = " << fmax[mask] << "\n";
    }

    cout << "\n===== SOS Superset Sum =====\n";
    auto fsup = sosDPSumSuperset(g, n);
    cout << "f[000] = sum over all 8 supersets = " << fsup[0] << "\n"; // 0+1+2+3+4+5+6+7 = 28
    cout << "f[111] = sum over supersets of 111 = " << fsup[7] << "\n"; // only {111}

    cout << "\n===== Möbius Inversion (recover g from f) =====\n";
    auto f_for_inversion = sosDPSum(g, n);
    auto g_recovered = sosMobiusInverse(f_for_inversion, n);
    cout << "Original g: "; for (int x : g) cout << x << " "; cout << "\n";
    cout << "Recovered g: "; for (int x : g_recovered) cout << x << " "; cout << "\n";

    return 0;
}
