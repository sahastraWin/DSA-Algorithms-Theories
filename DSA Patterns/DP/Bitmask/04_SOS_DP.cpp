/*
 * Problem: Given an array A of size 2^N,
 * compute for each mask:
 * F[mask] = sum of A[sub] for all subsets sub of mask
 *
 * Naive approach: O(3^N) — iterate all subsets of each mask
 * SOS DP: O(N * 2^N) — much faster
 *
 * Input:
 * N = 3, A = [1, 2, 3, 4, 5, 6, 7, 8]
 * (indices 0..7 = masks 000..111)
 *
 * Output: F[7] = 1+2+3+4+5+6+7+8 = 36 (all are subsets of 111)
 *         F[5] = A[0]+A[1]+A[4]+A[5] = 1+2+5+6=14
 *         (subsets of 5=101 are 000,001,100,101 = indices 0,1,4,5)
 *
 * Intuition:
 * - dp[mask][i] = sum of A[sub] for all subsets sub of mask
 *   that agree with mask on bits i, i+1, ..., N-1
 *   (i.e., we've "decided" bits i..N-1, still free to vary bits 0..i-1)
 * - Recurrence:
 *   If bit i is NOT set in mask: dp[mask][i] = dp[mask][i-1]
 *     (bit i is 0 in mask, so no subset can have bit i = 1)
 *   If bit i IS set in mask:
 *     dp[mask][i] = dp[mask][i-1] + dp[mask^(1<<i)][i-1]
 *     (either subset has bit i = 0, OR bit i = 1)
 * - Space optimize: dp[mask][i] → update in-place along bit dimension
 *
 * In-place version:
 * For each bit i from 0 to N-1:
 *   For each mask:
 *     If bit i is set in mask:
 *       F[mask] += F[mask ^ (1<<i)]
 *       (add contribution from subsets that DON'T have bit i)
 *
 * TC: O(N * 2^N)
 * SC: O(2^N)
 */

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 20;
long long F[1 << MAXN]; // F[mask] = sum over all subsets of mask
int n;

void sosDP() {
    // F[] is initialized with A[] values before calling this
    for (int i = 0; i < n; i++) {           // for each bit position
        for (int mask = 0; mask < (1 << n); mask++) {
            if (mask & (1 << i)) {           // if bit i is set in mask
                F[mask] += F[mask ^ (1 << i)]; // add subsets without bit i
            }
        }
    }
}

// Reverse SOS: F[mask] = sum of A[super] for all supersets of mask
void reverseSosDP() {
    for (int i = 0; i < n; i++) {
        for (int mask = (1 << n) - 1; mask >= 0; mask--) {
            if (!(mask & (1 << i))) {           // bit i is NOT set in mask
                F[mask] += F[mask | (1 << i)];  // add supersets with bit i
            }
        }
    }
}

int main() {
    cin >> n;
    int sz = (1 << n);
    for (int i = 0; i < sz; i++) cin >> F[i];

    sosDP();

    for (int mask = 0; mask < sz; mask++)
        cout << "F[" << mask << "] = " << F[mask] << "\n";

    /*
     * TC: O(N * 2^N)
     * SC: O(2^N)
     */
}
