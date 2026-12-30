/*
 * Problem: Given chocolate bar with N chunks, each with sweetness value.
 * You want to split into exactly K+1 pieces (K cuts).
 * You give pieces to K friends and keep ONE piece for yourself.
 * Friends always take the piece with max sweetness.
 * Maximize YOUR minimum sweetness (i.e., maximize minimum of all pieces
 * since you get the worst one after friends take best ones).
 *
 * Input:
 * sweetness = [1, 2, 3, 4, 5, 6, 7, 8, 9], K = 5
 * Output: 6
 *
 * Intuition:
 * - You want to MAXIMIZE the MINIMUM piece sweetness
 * - This is equivalent to: partition into K+1 parts, maximize minimum sum
 * - Binary search on answer X (minimum sweetness):
 *   Can we cut chocolate into K+1 pieces each with sum >= X?
 *   Greedy check: greedily extend each piece until adding next chunk
 *   would make sum < X → cut here
 * - Binary search range: lo = min(sweetness), hi = sum(sweetness)
 *   (sum/(K+1) is a tighter upper bound, but the wider range is also correct)
 *
 * WHY GREEDY CHECK WORKS:
 * If we can make K+1 pieces each with sum >= X:
 * → greedily making each piece as SMALL as possible (but >= X)
 *   leaves the MOST room for future pieces
 * → greedy gives the MAXIMUM number of valid pieces
 * → if this count >= K+1, answer X is achievable
 *
 * TC: O(N log(Sum))
 * SC: O(1)
 */

#include <bits/stdc++.h>
using namespace std;

bool canSplit(vector<int>& sweet, int K, long long minSweetness) {
    /*
     * Intuition:
     * - Greedily form pieces with sum >= minSweetness
     * - Count how many such pieces we can form
     * - If count >= K+1 → feasible (we can give K friends + keep 1)
     */
    int pieces = 0;
    long long curSum = 0;

    for (int s : sweet) {
        curSum += s;
        if (curSum >= minSweetness) {
            pieces++;
            curSum = 0;
        }
    }
    return pieces >= K + 1;  // K+1 total pieces needed
}

long long maximizeMinSweetness(vector<int>& sweet, int K) {
    long long lo = *min_element(sweet.begin(), sweet.end());
    long long hi = 0;
    for (int s : sweet) hi += s;

    long long ans = lo;
    while (lo <= hi) {
        long long mid = (lo + hi) / 2;
        if (canSplit(sweet, K, mid)) {
            ans = mid;     // mid is achievable → try higher
            lo = mid + 1;
        } else {
            hi = mid - 1;  // mid too high → lower it
        }
    }
    return ans;
}

int main() {
    int n, K;
    cin >> n >> K;
    vector<int> sweet(n);
    for (int i = 0; i < n; i++) cin >> sweet[i];
    cout << maximizeMinSweetness(sweet, K) << "\n";

    /*
     * TC: O(N * log(Sum))
     * SC: O(1)
     */
}
