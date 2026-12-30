/*
 * Longest Increasing Subsequence (LIS)
 * Theory code from the "DP" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

// O(n^2) DP
int lisN2(vector<int>& arr) {
    int n = arr.size();
    vector<int> dp(n, 1);
    int ans = 1;
    for (int i = 1; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (arr[j] < arr[i])
                dp[i] = max(dp[i], dp[j] + 1);
        }
        ans = max(ans, dp[i]);
    }
    return ans;
}

int lisNLogN(vector<int>& arr) {
    vector<int> tails;  // tails[i] = smallest tail of all IS of length i+1
    for (int x : arr) {
        // Find first tail >= x (lower_bound for strictly increasing)
        auto it = lower_bound(tails.begin(), tails.end(), x);
        if (it == tails.end())
            tails.push_back(x);  // extend LIS
        else
            *it = x;             // replace to keep tails minimal
    }
    return tails.size();
}

int main() {
    vector<int> a = {10, 9, 2, 5, 3, 7, 101, 18};
    assert(lisN2(a) == 4 && lisNLogN(a) == 4);
    cout << "Longest Increasing Subsequence (LIS): all checks passed\n";
    return 0;
}
