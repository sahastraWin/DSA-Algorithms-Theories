#include <bits/stdc++.h>
using namespace std;

string numStr;
int n; // number of digits
long long memo[20][200][2]; // [pos][sum][tight]

long long solve(int pos, int sum, bool tight, int targetSum) {
    if (sum > targetSum) return 0;  // prune
    if (pos == n) return 1;         // a valid number is complete

    if (memo[pos][sum][tight] != -1) return memo[pos][sum][tight];

    int limit = tight ? (numStr[pos] - '0') : 9;
    long long result = 0;

    for (int digit = 0; digit <= limit; digit++) {
        result += solve(pos + 1, sum + digit, tight && (digit == limit), targetSum);
    }
    return memo[pos][sum][tight] = result;
}

long long countWithDigitSumAtMost(long long N, int K) {
    numStr = to_string(N);
    n = numStr.size();
    memset(memo, -1, sizeof(memo));
    return solve(0, 0, true, K);
}

int main() {
    cout << countWithDigitSumAtMost(100, 5) << "\n"; // 22
    return 0;
}

/*
🧠 INTUITION:
Build the number digit by digit from the left. While "tight", the next digit is
capped by N's digit at that position. Once we place a smaller digit, we are
free (tight = false) and the sub-answer depends only on (pos, sum), so it can
be memoized.

⏱️ TC / SC:
Time O(digits * sumStates * 10), Space O(digits * sumStates * 2)
*/
