#include <bits/stdc++.h>
using namespace std;

const long long INF = LLONG_MAX / 4;
vector<long long> prefix;
vector<long long> previousLayer, currentLayer;

// cost of grouping elements k..j-1 (0-based, half-open)
long long groupCost(int k, int j) {
    long long groupSum = prefix[j] - prefix[k];
    return groupSum * groupSum;
}

void compute(int low, int high, int optLow, int optHigh) {
    if (low > high) return;

    int mid = (low + high) / 2;
    long long best = INF;
    int bestK = optLow;

    for (int k = optLow; k <= min(mid - 1, optHigh); k++) {
        if (previousLayer[k] >= INF) continue;
        long long candidate = previousLayer[k] + groupCost(k, mid);
        if (candidate < best) {
            best = candidate;
            bestK = k;
        }
    }
    currentLayer[mid] = best;

    compute(low, mid - 1, optLow, bestK);
    compute(mid + 1, high, bestK, optHigh);
}

long long splitIntoGroups(vector<int>& nums, int m) {
    int n = nums.size();
    prefix.assign(n + 1, 0);
    for (int i = 0; i < n; i++) prefix[i + 1] = prefix[i] + nums[i];

    // Layer 1: one group covering the first j elements
    previousLayer.assign(n + 1, INF);
    for (int j = 1; j <= n; j++) previousLayer[j] = groupCost(0, j);

    for (int group = 2; group <= m; group++) {
        currentLayer.assign(n + 1, INF);
        compute(group, n, group - 1, n - 1);
        previousLayer = currentLayer;
    }
    return previousLayer[n];
}

int main() {
    vector<int> nums = {1, 2, 3, 4, 5};
    cout << splitIntoGroups(nums, 2) << "\n"; // 117 ([1,2,3] and [4,5])
    return 0;
}

/*
🧠 INTUITION:
If opt(j) never decreases as j increases, solve the middle j by brute force
inside the allowed k-range, then recurse: the left half can only use k <= bestK
and the right half only k >= bestK. Each recursion level scans O(n) in total
and there are O(log n) levels.

⏱️ TC / SC:
Time O(m * n log n), Space O(n)
*/
