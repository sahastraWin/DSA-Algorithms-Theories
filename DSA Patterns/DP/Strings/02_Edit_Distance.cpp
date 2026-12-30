/*
 * Problem: Given two strings s and t, find the minimum number of operations
 * to convert s into t. Allowed operations (each costs 1):
 * 1. Insert a character
 * 2. Delete a character
 * 3. Replace a character
 *
 * Input:
 * s = "horse"
 * t = "ros"
 *
 * Output: 3
 * horse → rorse (replace h→r)
 * rorse → rose  (delete r)
 * rose  → ros   (delete e)
 *
 * Intuition:
 * - dp[i][j] = min operations to convert s[0..i-1] to t[0..j-1]
 * - Base cases:
 *   dp[i][0] = i  (delete all i chars of s to get empty string)
 *   dp[0][j] = j  (insert all j chars to get t from empty string)
 * - If s[i-1] == t[j-1]: no operation needed for this char
 *   → dp[i][j] = dp[i-1][j-1]
 * - If s[i-1] != t[j-1]: try all 3 operations, take minimum:
 *   → Replace s[i-1] with t[j-1]: dp[i-1][j-1] + 1
 *     (after replacing, s[0..i-2] must match t[0..j-2])
 *   → Delete s[i-1]: dp[i-1][j] + 1
 *     (remove last char of s, still need to match full t[0..j-1])
 *   → Insert t[j-1] at end of s: dp[i][j-1] + 1
 *     (insert t[j-1], so s[0..i-1] must now match t[0..j-2])
 *
 * MEMORY AID:
 *        ""  r  o  s
 *   ""  [ 0  1  2  3 ]
 *   h   [ 1  1  2  3 ]
 *   o   [ 2  2  1  2 ]
 *   r   [ 3  2  2  2 ]
 *   s   [ 4  3  3  2 ]
 *   e   [ 5  4  4  3 ]
 *
 * TC: O(N * M)
 * SC: O(N * M) → O(M) with rolling array
 */

#include <bits/stdc++.h>
using namespace std;

int dp[1005][1005];

int editDistance(string& s, string& t) {
    int n = s.size(), m = t.size();

    // Base cases
    for (int i = 0; i <= n; i++) dp[i][0] = i;  // delete all of s
    for (int j = 0; j <= m; j++) dp[0][j] = j;  // insert all of t

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s[i-1] == t[j-1]) {
                dp[i][j] = dp[i-1][j-1];  // no operation needed
            } else {
                dp[i][j] = 1 + min({
                    dp[i-1][j-1],  // replace
                    dp[i-1][j],    // delete from s
                    dp[i][j-1]     // insert into s
                });
            }
        }
    }
    return dp[n][m];
}

// Space optimized O(M)
int editDistanceOptimized(string& s, string& t) {
    int n = s.size(), m = t.size();
    vector<int> prev(m+1), curr(m+1);

    for (int j = 0; j <= m; j++) prev[j] = j;

    for (int i = 1; i <= n; i++) {
        curr[0] = i;
        for (int j = 1; j <= m; j++) {
            if (s[i-1] == t[j-1])
                curr[j] = prev[j-1];
            else
                curr[j] = 1 + min({prev[j-1], prev[j], curr[j-1]});
        }
        swap(prev, curr);
    }
    return prev[m];
}

int main() {
    string s, t;
    cin >> s >> t;
    cout << editDistance(s, t) << "\n";

    /*
     * TC: O(N * M)
     * SC: O(N * M) full, O(M) optimized
     */
}
