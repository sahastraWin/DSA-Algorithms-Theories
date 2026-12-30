#include <bits/stdc++.h>
using namespace std;

vector<long long> hullSlope, hullIntercept;
int headIndex = 0;

// Is the middle line useless given the first and the new line?
bool isBad(int first, int middle, long long newSlope, long long newIntercept) {
    return (__int128)(newIntercept - hullIntercept[first]) * (hullSlope[first] - hullSlope[middle])
        <= (__int128)(hullIntercept[middle] - hullIntercept[first]) * (hullSlope[first] - newSlope);
}

void addLine(long long slope, long long intercept) {
    while ((int)hullSlope.size() - headIndex >= 2 &&
           isBad(hullSlope.size() - 2, hullSlope.size() - 1, slope, intercept)) {
        hullSlope.pop_back();
        hullIntercept.pop_back();
    }
    hullSlope.push_back(slope);
    hullIntercept.push_back(intercept);
    headIndex = min(headIndex, (int)hullSlope.size() - 1);
}

long long queryMin(long long x) {
    // x only increases, so the pointer only moves forward
    while (headIndex + 1 < (int)hullSlope.size() &&
           hullSlope[headIndex + 1] * x + hullIntercept[headIndex + 1]
               <= hullSlope[headIndex] * x + hullIntercept[headIndex]) {
        headIndex++;
    }
    return hullSlope[headIndex] * x + hullIntercept[headIndex];
}

// dp[0] = 0, dp[i] = min over j < i of dp[j] + b[j] * a[i]
long long chtDP(vector<long long>& a, vector<long long>& b) {
    int n = a.size();
    vector<long long> dp(n, 0);

    hullSlope.clear();
    hullIntercept.clear();
    headIndex = 0;

    addLine(b[0], dp[0]);
    for (int i = 1; i < n; i++) {
        dp[i] = queryMin(a[i]);
        addLine(b[i], dp[i]);
    }
    return dp[n - 1];
}

int main() {
    vector<long long> a = {1, 2, 3, 4, 5};
    vector<long long> b = {5, 4, 3, 2, 0};
    cout << chtDP(a, b) << "\n"; // 25
    return 0;
}

/*
🧠 INTUITION:
For a fixed query x, the best j is the line with the smallest value at x. Only
lines on the LOWER ENVELOPE can ever win, so we keep just those. Because slopes
decrease and x increases, new lines join at the back and the optimal line
only moves forward, which gives amortized O(1) per step.

⏱️ TC / SC:
Time O(n) amortized (monotone slopes and queries), Space O(n)
With arbitrary order: O(n log n) using binary search or Li Chao tree
*/
