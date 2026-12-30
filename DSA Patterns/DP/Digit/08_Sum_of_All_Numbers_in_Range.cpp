/*
 * Problem:
 * Find the sum of all integers in range [L, R].
 * (Use Digit DP to find sum of all numbers in [0, N],
 *  then answer = sumUpTo(R) - sumUpTo(L-1))
 *
 * Input:
 * L = 1, R = 10
 * Output: 55  (1+2+...+10 = 55)
 *
 * Input:
 * L = 1, R = 100
 * Output: 5050
 *
 * Intuition:
 * - Instead of counting, accumulate SUM
 * - dp returns (count of valid numbers, their sum)
 * - At each position pos, when we place digit d:
 *   The contribution of d to the total sum depends on its position:
 *   d * 10^(remaining_positions) * count_of_completions
 *   PLUS sum from recursive calls
 * - Easier: track both count and sum together
 * - sum(pos, tight, started) returns pair (count, sum)
 *   count = how many valid numbers from this state
 *   sum   = sum of all those valid numbers
 * - When placing digit d at position pos with (len - pos - 1) positions left:
 *   contribution = d * pow10[len-pos-1] * count_from_next_state
 *                + sum_from_next_state
 *
 * TC: O(log(R) * 2 * 2 * 10) = O(log R)
 * SC: O(log(R) * 4) = O(log R)
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * Intuition:
 * - solve returns {count, sum} pair
 * - count = number of valid integers from current state to end
 * - sum   = sum of all those integers
 * - When we place digit d at position pos:
 *   The value d contributes d * 10^(remaining digits) to each number formed
 *   remaining = len - pos - 1
 *   So digit d's positional contribution = d * pow10[remaining] * (count of completions)
 *   Plus the sub-sum from remaining positions
 */

string num;
long long pow10[20];
// memo: stores {count, sum} — use two separate arrays
long long memoCount[20][2][2];
long long memoSum[20][2][2];
bool computed[20][2][2];

pair<long long, long long> solve(int pos, int tight, int started) {
    if (pos == (int)num.size())
        return {started ? 1 : 0, 0};

    if (computed[pos][tight][started])
        return {memoCount[pos][tight][started], memoSum[pos][tight][started]};

    int limit = tight ? (num[pos] - '0') : 9;
    long long totalCount = 0, totalSum = 0;
    int remaining = (int)num.size() - pos - 1;

    for (int d = 0; d <= limit; d++) {
        int newTight   = tight && (d == limit);
        int newStarted = started || (d != 0);

        auto [cnt, sm] = solve(pos + 1, newTight, newStarted);

        totalCount += cnt;
        // Digit d at this position contributes d * 10^remaining to each of cnt numbers
        totalSum   += sm + (long long)d * pow10[remaining] * cnt;
    }

    computed[pos][tight][started] = true;
    memoCount[pos][tight][started] = totalCount;
    memoSum[pos][tight][started]   = totalSum;
    return {totalCount, totalSum};
}

long long sumUpTo(long long N) {
    if (N < 0) return 0;
    num = to_string(N);
    memset(computed, false, sizeof(computed));
    return solve(0, 1, 0).second;
}

int main() {
    // Precompute powers of 10
    pow10[0] = 1;
    for (int i = 1; i < 20; i++) pow10[i] = pow10[i-1] * 10;

    long long L, R;
    cin >> L >> R;
    cout << sumUpTo(R) - sumUpTo(L - 1) << "\n";

    /*
     * TC: O(log(R) * 2 * 2 * 10) = O(log R)
     * SC: O(log(R) * 4) = O(log R)
     */
}
