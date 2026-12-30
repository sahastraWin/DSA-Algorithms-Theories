/*
 * ============================================================
 * QUESTION: Edit Distance (Levenshtein Distance)
 * ============================================================
 * Given two strings s and t, find the MINIMUM NUMBER of operations
 * to convert string s into string t. Allowed operations:
 *   1. INSERT  a character
 *   2. DELETE  a character
 *   3. REPLACE a character
 *
 * Example:
 *   s = "horse", t = "ros"
 *   Output: 3
 *   (horse → rorse (replace h→r) → rose (delete r) → ros (delete e))
 *
 *   s = "intention", t = "execution"
 *   Output: 5
 *
 * ============================================================
 * INTUITION (How to Think):
 * ============================================================
 * - dp[i][j] = min operations to convert s[0..i-1] into t[0..j-1].
 * - Think: we're aligning prefixes of s and t optimally.
 *
 * - CASE 1: s[i-1] == t[j-1]  → characters match, no operation needed.
 *     dp[i][j] = dp[i-1][j-1]
 *
 * - CASE 2: s[i-1] != t[j-1]  → must do 1 operation, then solve subproblem.
 *     DELETE  s[i-1]:         dp[i-1][j]   + 1  (remove from s, align i-1 to j)
 *     INSERT  t[j-1] into s:  dp[i][j-1]   + 1  (insert into s, now matches t[j-1])
 *     REPLACE s[i-1] with t[j-1]: dp[i-1][j-1] + 1  (char replaced, done)
 *     dp[i][j] = 1 + min(dp[i-1][j], dp[i][j-1], dp[i-1][j-1])
 *
 * - Base cases:
 *     dp[i][0] = i  (delete all i characters of s to get empty string)
 *     dp[0][j] = j  (insert j characters to convert empty s into t[0..j-1])
 *
 * SPACE OPTIMIZATION:
 * - Only need PREVIOUS ROW to compute current row.
 * - Use two 1D arrays (prev, curr) and swap after each row.
 * - Make s the LONGER string so columns = shorter string → O(min(n,m)).
 *
 * ============================================================
 * TC: O(n * m)       — n = len(s), m = len(t)
 * SC: O(min(n, m))   — space-optimized two-row approach
 * ============================================================
 */

#include <bits/stdc++.h>
using namespace std;

int main()
{
    string s, t;
    cin >> s >> t;
    int n = s.size(), m = t.size();

    // Ensure s is the longer string (columns = shorter = t → O(min(n,m)) space)
    if (n < m)
    {
        swap(s, t);
        swap(n, m);
    }

    vector<int> prev(m + 1), curr(m + 1);

    // Base: convert empty s to t[0..j-1] requires j insertions
    for (int j = 0; j <= m; j++)
        prev[j] = j;

    for (int i = 1; i <= n; i++)
    {
        curr[0] = i; // convert s[0..i-1] to empty t = i deletions
        for (int j = 1; j <= m; j++)
        {
            if (s[i - 1] == t[j - 1])
            {
                curr[j] = prev[j - 1]; // characters match, no operation
            }
            else
            {
                curr[j] = 1 + min({prev[j - 1],   // replace
                                   prev[j],       // delete from s
                                   curr[j - 1]}); // insert into s
            }
        }
        swap(prev, curr);
    }

    cout << prev[m] << "\n";
    return 0;
}
