/*
=============================================================================
    DP PATTERN 25: DIGIT DP
    Category: Advanced DP
    State: dp[index][tight_constraint][sum/property]
=============================================================================
INTUITION:
  Count numbers in range [L, R] satisfying a given property.
  Typical properties: digit sum, digit count, divisibility, no repeated digits.

  KEY STATES:
    index  = current digit position (left to right)
    tight  = are we still bounded by the upper limit?
             (true: can only place digits 0..limit[index]; false: 0..9 free)
    property = accumulated value (digit sum, mod, etc.)

  APPROACH:
    f(R) - f(L-1) where f(n) = count of valid numbers in [0, n].

  RECURRENCE:
    At position 'pos', choose digit d (0 to max_digit):
      If tight and d == limit[pos]: recurse with tight = true
      If tight and d < limit[pos]:  recurse with tight = false
      If not tight: all 0..9 allowed, recurse with tight = false

  MEMOIZATION: memo[pos][tight][property] avoids recomputation.
  When tight is false, the result doesn't depend on the actual number,
  so cache only the tight=false states (or include tight in the state).

  TC: O(digits * 2 * property_states)   SC: same
*/

#include <bits/stdc++.h>
using namespace std;

// Example: Count numbers in [1, n] with digit sum == target
// Extension: count in [L, R] = f(R) - f(L-1)
string num;
int TARGET_SUM;
map<tuple<int,bool,int>, long long> memo;

long long digitDP(int pos, bool tight, int sumSoFar) {
    if (pos == (int)num.size()) return (sumSoFar == TARGET_SUM) ? 1 : 0;

    auto key = make_tuple(pos, tight, sumSoFar);
    if (memo.count(key)) return memo[key];

    int maxD = tight ? (num[pos] - '0') : 9;
    long long result = 0;

    for (int d = 0; d <= maxD; d++) {
        bool newTight = tight && (d == maxD);
        result += digitDP(pos + 1, newTight, sumSoFar + d);
    }
    return memo[key] = result;
}

long long countDigitSum(long long n, int target) {
    if (n < 0) return 0;
    num = to_string(n);
    TARGET_SUM = target;
    memo.clear();
    return digitDP(0, true, 0);
}

// Count numbers in [L, R] with digit sum == target
long long countInRange(long long L, long long R, int target) {
    return countDigitSum(R, target) - countDigitSum(L - 1, target);
}

// Example 2: Count numbers with no two adjacent digits same (for practice)
map<tuple<int,bool,int>, long long> memo2;

long long dpNoAdj(int pos, bool tight, int prevDigit, const string& s) {
    if (pos == (int)s.size()) return 1;
    auto key = make_tuple(pos, tight, prevDigit);
    if (memo2.count(key)) return memo2[key];

    int maxD = tight ? (s[pos] - '0') : 9;
    long long result = 0;
    for (int d = 0; d <= maxD; d++) {
        if (d == prevDigit) continue; // no two adjacent same
        result += dpNoAdj(pos + 1, tight && (d == maxD), d, s);
    }
    return memo2[key] = result;
}

long long countNoAdjSame(long long n) {
    if (n <= 0) return 0;
    string s = to_string(n);
    memo2.clear();
    return dpNoAdj(0, true, -1, s);
}

int main() {
    cout << "Digit DP:\n";

    cout << "Count numbers [1, 100] with digit sum = 10:\n";
    cout << "  " << countInRange(1, 100, 10) << "\n"; // Expected: 1 (only 19,28,...: actually 10,19,28,37,46,55,64,73,82,91,100)

    cout << "\nNumbers in [1,100] with digit sum = 10:\n";
    int cnt = 0;
    for (int i = 1; i <= 100; i++) {
        int s = 0; int tmp = i;
        while (tmp) { s += tmp % 10; tmp /= 10; }
        if (s == 10) { cout << "  " << i; cnt++; }
    }
    cout << "\n  Count = " << cnt << "\n";

    cout << "\nDP answer: " << countInRange(1, 100, 10) << " (should match " << cnt << ")\n";

    cout << "\nCount numbers [1, 20] with no two adjacent same digits:\n";
    cout << "  " << countNoAdjSame(20) << "\n";

    return 0;
}
