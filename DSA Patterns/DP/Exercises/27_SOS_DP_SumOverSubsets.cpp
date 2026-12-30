/*
=============================================================================
    DP PATTERN 27: SOS DP (SUM OVER SUBSETS)
    Category: Advanced DP
    State: dp[mask] in O(N * 2^N)
=============================================================================
INTUITION:
  For each bitmask, compute the sum of f(submask) over all submasks.
  Naive approach: O(3^N) — enumerate all subsets of each mask.
  SOS DP: O(N * 2^N) — much faster.

  RECURRENCE (process bit by bit):
    dp[mask][i] = sum of f(S) for all subsets S of mask that differ from mask
                  only in bits 0..i.
    Base: dp[mask][-1] = f[mask]
    Transition:
      dp[mask][i] = dp[mask][i-1]                           (bit i is 0 in mask)
      dp[mask][i] = dp[mask][i-1] + dp[mask ^ (1<<i)][i-1]  (bit i is 1 in mask)

  IMPLEMENTATION (in-place, iterate over bits):
    for bit i from 0 to N-1:
      for mask from 0 to 2^N - 1:
        if mask has bit i set:
          dp[mask] += dp[mask ^ (1<<i)]

  APPLICATIONS:
    - AND/OR convolution
    - Maximum XOR subset sum
    - Counting occurrences of each bitmask pattern
    - Graph problems (e.g., broken profile DP)

  TC: O(N * 2^N)   SC: O(2^N)
*/

#include <bits/stdc++.h>
using namespace std;

// f[mask] = some value defined for each subset
// After SOS DP: dp[mask] = sum of f[S] for all S subset of mask
vector<long long> sosDP(vector<long long>& f, int N) {
    vector<long long> dp = f; // copy
    for (int i = 0; i < N; i++)
        for (int mask = 0; mask < (1 << N); mask++)
            if (mask & (1 << i))
                dp[mask] += dp[mask ^ (1 << i)];
    return dp;
}

// SOS DP over SUPERsets (sum over all supersets of each mask)
vector<long long> sosSuperset(vector<long long>& f, int N) {
    vector<long long> dp = f;
    for (int i = 0; i < N; i++)
        for (int mask = (1 << N) - 1; mask >= 0; mask--)
            if (!(mask & (1 << i)))
                dp[mask] += dp[mask | (1 << i)];
    return dp;
}

// Example: For each subset, count how many elements have all bits that form some given pattern
// Classic problem: given array a[], for each mask find sum of a[S] for all S subset of mask
void demo() {
    int N = 3; // 3 bits, 2^3 = 8 masks
    // Define f[mask]: value at each mask
    vector<long long> f(1 << N, 0);
    // f[0b001] = 1, f[0b010] = 2, f[0b100] = 4, etc.
    for (int mask = 0; mask < (1 << N); mask++) f[mask] = mask;

    cout << "Original f[mask]:\n";
    for (int mask = 0; mask < (1 << N); mask++)
        cout << "  f[" << bitset<3>(mask) << "] = " << f[mask] << "\n";

    auto dp = sosDP(f, N);
    cout << "\nAfter SOS DP (sum over subsets):\n";
    for (int mask = 0; mask < (1 << N); mask++) {
        cout << "  dp[" << bitset<3>(mask) << "] = " << dp[mask] << " (subsets: ";
        for (int sub = mask; sub > 0; sub = (sub-1) & mask)
            cout << f[sub] << " ";
        cout << f[0]; // include 0 subset
        cout << ")\n";
    }
}

int main() {
    cout << "SOS DP (Sum Over Subsets):\n\n";
    demo();

    cout << "\nVerification (brute force vs SOS):\n";
    int N = 4;
    vector<long long> f(1 << N);
    for (int i = 0; i < (1 << N); i++) f[i] = rand() % 10;

    auto dp = sosDP(f, N);

    // Brute force
    bool ok = true;
    for (int mask = 0; mask < (1 << N); mask++) {
        long long brute = 0;
        for (int sub = mask; ; sub = (sub-1) & mask) {
            brute += f[sub];
            if (sub == 0) break;
        }
        if (brute != dp[mask]) { ok = false; break; }
    }
    cout << "  SOS matches brute force: " << boolalpha << ok << "\n";

    return 0;
}
