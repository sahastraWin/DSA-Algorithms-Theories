/*
 * Problem:
 * Count pairs (a, b) where 0 <= a, b <= N and a XOR b <= K.
 *
 * Input:
 * N = 5, K = 2
 * Output: 16
 * XOR 0: 6 pairs (a,a); XOR 1: (0,1),(2,3),(4,5) and swapped = 6;
 * XOR 2: (0,2),(1,3) and swapped = 4 → 6+6+4 = 16
 *
 * Intuition:
 * - Fix a, find count of b in [0, N] such that a XOR b <= K
 * - Better: count pairs directly using Digit DP on both a and b simultaneously
 * - State: (pos, tightA, tightB, xorTight)
 *   tightA = 1: a's prefix equals N's prefix
 *   tightB = 1: b's prefix equals N's prefix
 *   xorTight = 1: XOR so far equals K's prefix (constrained on XOR side)
 * - At each bit position, try all combinations of bits (bitA, bitB):
 *   XOR bit = bitA XOR bitB
 *   Check: is XOR bit consistent with xorTight constraint?
 * - This is a 3-way tight constraint problem
 *
 * TC: O(log(N) * 2 * 2 * 2 * 4) = O(log N)
 *     (4 combinations of (bitA, bitB) per position)
 * SC: O(log(N) * 8) = O(log N)
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * Intuition:
 * - Build a and b bit by bit simultaneously
 * - tightA: a is still bounded by N from above
 * - tightB: b is still bounded by N from above
 * - xorTight: a XOR b is still bounded by K from above
 *   xorTight=1 means xor so far = prefix of K
 *   xorTight=0 means xor so far < prefix of K (already valid)
 * - At each bit position try (da, db) in {0,1}x{0,1}:
 *   xorBit = da XOR db
 *   If xorTight=1 and xorBit > K's bit: INVALID (XOR exceeds K)
 *   If xorTight=1 and xorBit < K's bit: xorTight becomes 0 (XOR already < K)
 *   If xorTight=1 and xorBit == K's bit: xorTight stays 1
 */

int N_bits[65], K_bits[65];
int BITS;
long long memo[65][2][2][2];

long long solve(int pos, int tightA, int tightB, int xorTight) {
    if (pos == BITS) return 1;  // valid pair

    if (memo[pos][tightA][tightB][xorTight] != -1)
        return memo[pos][tightA][tightB][xorTight];

    int limitA = tightA ? N_bits[pos] : 1;
    int limitB = tightB ? N_bits[pos] : 1;
    long long result = 0;

    for (int da = 0; da <= limitA; da++) {
        for (int db = 0; db <= limitB; db++) {
            int xorBit = da ^ db;
            int kBit   = K_bits[pos];

            // Check XOR constraint
            if (xorTight && xorBit > kBit) continue;  // XOR would exceed K

            int newTightA  = tightA  && (da == limitA);
            int newTightB  = tightB  && (db == limitB);
            int newXorTight = xorTight && (xorBit == kBit);

            result += solve(pos + 1, newTightA, newTightB, newXorTight);
        }
    }

    return memo[pos][tightA][tightB][xorTight] = result;
}

long long countPairs(long long N, long long K) {
    // Convert N and K to binary representations (MSB first)
    BITS = 0;
    long long tmp = max(N, K);   // K may need more bits than N
    while (tmp > 0) { BITS++; tmp >>= 1; }
    if (BITS == 0) BITS = 1;

    for (int i = BITS - 1; i >= 0; i--) {
        N_bits[BITS - 1 - i] = (N >> i) & 1;
        K_bits[BITS - 1 - i] = (K >> i) & 1;
    }

    memset(memo, -1, sizeof(memo));
    return solve(0, 1, 1, 1);
}

int main() {
    long long N, K;
    cin >> N >> K;
    cout << countPairs(N, K) << "\n";

    /*
     * TC: O(log(N) * 2 * 2 * 2 * 4) = O(log N)
     * SC: O(log(N) * 8) = O(log N)
     */
}
