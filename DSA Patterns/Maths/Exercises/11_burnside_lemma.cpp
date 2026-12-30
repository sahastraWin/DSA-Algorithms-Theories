/*
=============================================================================
  BURNSIDE'S LEMMA
=============================================================================
  INTUITION:
  Burnside's Lemma counts the number of DISTINCT objects under a group
  of symmetries (rotations, reflections, etc.).

  Formula:
    Distinct objects = (1 / |G|) * Σ_{g in G} |Fix(g)|
  where |Fix(g)| = number of configurations fixed by symmetry g.

  Classic example: necklaces with n beads, each colored with k colors.
  Under rotation symmetry group Z_n:
    Rotation by i positions fixes a coloring iff it has period gcd(i, n).
    |Fix(rotation_i)| = k^gcd(i, n)

  Distinct necklaces = (1/n) * Σ_{i=0}^{n-1} k^gcd(i, n)

  Think: instead of counting all configurations directly (overcounts),
  we average the number of configurations UNCHANGED by each symmetry.
  A configuration counted by more symmetries gets "diluted" appropriately.

  TC: O(n log n)  — n iterations, each O(log n) for power
  SC: O(1)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1e9 + 7;

ll gcd(ll a, ll b) { while (b) { a %= b; swap(a, b); } return a; }

ll power(ll base, ll exp, ll mod) {
    ll result = 1; base %= mod;
    while (exp > 0) {
        if (exp & 1) result = result * base % mod;
        base = base * base % mod; exp >>= 1;
    }
    return result;
}

ll modInverse(ll a, ll mod) { return power(a, mod - 2, mod); }

// Count distinct necklaces with n beads and k colors (rotation only)
ll burnsideNecklace(int n, int k, ll mod) {
    ll total = 0;
    for (int i = 0; i < n; i++) {
        ll g = gcd((ll)i, (ll)n);
        total = (total + power(k, g, mod)) % mod;
    }
    return total % mod * modInverse(n, mod) % mod;
}

// Count distinct bracelets (necklaces + reflections) with n beads, k colors
ll burnsideBracelet(int n, int k, ll mod) {
    // Rotation group has n elements
    ll rotations = 0;
    for (int i = 0; i < n; i++) {
        ll g = gcd((ll)i, (ll)n);
        rotations = (rotations + power(k, g, mod)) % mod;
    }

    // Reflection group:
    ll reflections = 0;
    if (n % 2 == 1) {
        // n odd: all n reflections fix ceil(n/2) beads
        reflections = (ll)n * power(k, (n + 1) / 2, mod) % mod;
    } else {
        // n/2 reflections through two beads: fix n/2+1 beads
        // n/2 reflections through two edges: fix n/2 beads
        reflections = ((ll)(n / 2) * power(k, n / 2 + 1, mod)
                    + (ll)(n / 2) * power(k, n / 2, mod)) % mod;
    }

    // Total = (rotations + reflections) / (2n)
    ll total = (rotations + reflections) % mod;
    return total % mod * modInverse(2 * n, mod) % mod;
}

// Count distinct colorings of a regular n-gon with k colors under rotation
ll colorPolygon(int n, int k) {
    return burnsideNecklace(n, k, MOD);
}

int main() {
    cout << "===== Necklaces (rotation symmetry only) =====\n";
    cout << "Format: n beads, k colors → distinct necklaces\n\n";

    for (int n = 1; n <= 8; n++) {
        for (int k : {2, 3}) {
            cout << "n=" << n << ", k=" << k << ": "
                 << burnsideNecklace(n, k, MOD) << "\n";
        }
    }

    cout << "\n===== Bracelets (rotation + reflection) =====\n";
    for (int n = 2; n <= 8; n++) {
        int k = 2;
        cout << "n=" << n << ", k=" << k
             << " → bracelets=" << burnsideBracelet(n, k, MOD)
             << ", necklaces=" << burnsideNecklace(n, k, MOD) << "\n";
    }
    // Bracelets ≤ Necklaces (reflection removes more duplicates)

    cout << "\n===== Coloring Regular Polygons =====\n";
    // Coloring a regular hexagon with 3 colors
    cout << "Distinct colorings of regular hexagon (3 colors): "
         << colorPolygon(6, 3) << "\n"; // 92

    cout << "Distinct colorings of square (2 colors): "
         << colorPolygon(4, 2) << "\n"; // 6
    // Verify: RRRR, RRRB, RRBR≡RBRR, RRBB, RBRB, RBBB — 6 distinct

    cout << "\n===== Large n, k =====\n";
    cout << "n=100, k=5 necklaces: " << burnsideNecklace(100, 5, MOD) << "\n";

    return 0;
}
