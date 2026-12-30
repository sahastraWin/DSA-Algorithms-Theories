/*
 * Problem:
 * A "lucky number" is a number where for every digit d present,
 * d appears exactly d times. (Example: 1224 → 1 appears 1 time ✓,
 * 2 appears 2 times ✓, 4 appears 0 times (not 4) ✗ → NOT lucky)
 * Example lucky: 1 (just "1": 1 appears once ✓),
 *                1333 (1 once ✓, 3 three times ✓),
 *                122 (1 once ✓, 2 twice ✓)
 * Count lucky numbers in [L, R].
 *
 * Input:
 * L = 1, R = 100
 * Output: 2   (1 and 22; the next lucky number is 122)
 *
 * Intuition:
 * - A lucky number is fixed by the SET of digits it uses: digit d is used d times.
 *   There are only 2^9 = 512 sets, and the length is the sum of the digits (<= 18).
 *   Digit 0 can never appear (it would have to appear 0 times).
 * - Listing every permutation is far too slow: the set {3,4,5,6} alone has
 *   18!/(3!4!5!6!) ≈ 5*10^8 arrangements. So COUNT them, do not generate them.
 * - countUpTo(X), for each set with total length len:
 *     len <  digits(X) → every arrangement counts: multinomial len!/(prod d!)
 *     len == digits(X) → digit-DP walk over X: at each position put a smaller
 *                        available digit and add the arrangements of the rest;
 *                        then follow X's own digit if it is still available
 *     len >  digits(X) → contributes 0
 * - Answer = countUpTo(R) - countUpTo(L-1)
 *
 * TC: O(2^9 * 18 * 9 * 9) per countUpTo
 * SC: O(1)
 */

#include <bits/stdc++.h>
using namespace std;

long long C[20][20];

// number of different arrangements of the multiset cnt[1..9]
long long arrangements(const array<int,10>& cnt) {
    int total = 0;
    long long ways = 1;
    for (int d = 1; d <= 9; d++) {
        total += cnt[d];
        ways *= C[total][cnt[d]];       // choose the positions of digit d
    }
    return ways;
}

long long countUpTo(long long X) {
    if (X <= 0) return 0;
    string s = to_string(X);
    int n = s.size();
    long long ans = 0;

    for (int set = 1; set < (1 << 9); set++) {
        array<int,10> cnt{};
        int len = 0;
        for (int d = 1; d <= 9; d++)
            if (set & (1 << (d - 1))) { cnt[d] = d; len += d; }
        if (len > 18 || len > n) continue;
        if (len < n) { ans += arrangements(cnt); continue; }

        bool equal = true;              // same length: walk along X
        for (int i = 0; i < n && equal; i++) {
            int cur = s[i] - '0';
            for (int d = 1; d < cur; d++)
                if (cnt[d]) { cnt[d]--; ans += arrangements(cnt); cnt[d]++; }
            if (cnt[cur]) cnt[cur]--;
            else equal = false;
        }
        if (equal) ans++;               // X itself is lucky
    }
    return ans;
}

int main() {
    for (int i = 0; i < 20; i++) {
        C[i][0] = 1;
        for (int j = 1; j <= i; j++) C[i][j] = C[i-1][j-1] + (j < i ? C[i-1][j] : 0);
    }
    long long L, R;
    cin >> L >> R;                      // 1 <= L <= R <= 10^18
    cout << countUpTo(R) - countUpTo(L - 1) << "\n";

    /*
     * TC: O(2^9 * 18 * 81)
     * SC: O(1)
     */
}
