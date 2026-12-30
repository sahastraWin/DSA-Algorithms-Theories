/*
 * Problem: Given a row of colored balls as string s.
 * At each step, insert one or more balls and remove groups
 * of >= 3 consecutive same-colored balls repeatedly.
 * Find minimum balls to insert to clear the board.
 *
 * Input: s = "RBYYBBRRB"
 * Output: 3
 *
 * Intuition:
 * - Clearing the middle of a string can bring two equal balls together, so plain
 *   dp[i][j] is not enough: we must remember how many equal balls already wait
 *   on the left of s[i].
 * - dp(i, j, k) = min inserts to clear s[i..j] when k balls of colour s[i]
 *   are already attached to the left of s[i]  (k = 0, 1 or 2; more is capped at 2)
 * - Choices:
 *   1. If k == 2: s[i] completes a group of 3 → it vanishes: dp(i+1, j, 0)
 *   2. If k < 2 : insert one ball of colour s[i]: 1 + dp(i, j, k+1)
 *   3. For any m in (i, j] with s[m] == s[i]: clear s[i+1..m-1] first, then
 *      s[i] joins s[m]: dp(i+1, m-1, 0) + dp(m, j, min(2, k+1))
 * - Assumes an unlimited supply of balls and that we may choose when a group of
 *   3 or more is removed.
 * - Trace: insert Y → YYY vanishes, B joins BB → BBB vanishes, R joins RR → RRR
 *   vanishes, one B is left and needs 2 more → 1 + 2 = 3
 *
 * TC: O(N^3)  (3 * N^2 states, O(N) choices for m)
 * SC: O(N^2)
 */

#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;
int dp[205][205][3];
string s;

int solve(int i, int j, int k) {
    if (i > j) return 0;
    int &res = dp[i][j][k];
    if (res != -1) return res;
    res = INF;

    // Choice 1 / 2: complete the group of three, or insert one more ball
    if (k == 2) res = solve(i + 1, j, 0);
    else        res = 1 + solve(i, j, k + 1);

    // Choice 3: clear the middle so that s[i] joins an equal ball s[m]
    for (int m = i + 1; m <= j; m++)
        if (s[m] == s[i])
            res = min(res, solve(i + 1, m - 1, 0) + solve(m, j, min(2, k + 1)));
    return res;
}

int zumaGame(const string& str) {
    s = str;
    memset(dp, -1, sizeof(dp));
    return solve(0, (int)s.size() - 1, 0);
}

int main() {
    string t; cin >> t;
    cout << zumaGame(t) << "\n";

    /*
     * TC: O(N^3)
     * SC: O(N^2)
     */
}
