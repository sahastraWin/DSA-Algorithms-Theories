/*
 * Problem: Given N ropes of different lengths, connect all ropes into one.
 * Cost to connect two ropes = sum of their lengths.
 * Find minimum total cost to connect all ropes.
 *
 * Input:
 * N = 4
 * Lengths = {4, 3, 2, 6}
 *
 * Output: 29
 * Step 1: Connect 2+3=5, cost=5,  ropes={4,5,6}
 * Step 2: Connect 4+5=9, cost=9,  ropes={6,9}
 * Step 3: Connect 6+9=15,cost=15, ropes={15}
 * Total = 5+9+15 = 29 ✓
 *
 * Intuition:
 * - GREEDY: Always connect the TWO SHORTEST ropes first
 * - WHY? Each rope's length is added to cost once for each time
 *   it's involved in a merge. Short ropes should be merged early
 *   so they contribute to fewer future merges.
 * - EXCHANGE ARGUMENT PROOF:
 *   Suppose we merge two non-shortest ropes first (costs more).
 *   Swapping to merge shortest first → equal or lower cost.
 *   (Similar to Huffman encoding optimality proof)
 * - Implementation: min-heap (priority queue) to always get two smallest
 * - This is GREEDY (no DP needed), but the INTUITION is DP-like:
 *   Think of it as building an optimal binary tree (Huffman tree)
 *   where leaves are rope lengths and internal nodes are merge costs
 *
 * TC: O(N log N)
 * SC: O(N) for priority queue
 */

#include <bits/stdc++.h>
using namespace std;

long long minCostRopes(vector<int>& ropes) {
    // Min-heap (priority queue with smallest at top)
    priority_queue<long long, vector<long long>, greater<long long>> pq;
    for (int r : ropes) pq.push(r);

    long long totalCost = 0;

    while (pq.size() > 1) {
        // Greedily pick two shortest ropes
        long long first = pq.top(); pq.pop();
        long long second = pq.top(); pq.pop();

        long long cost = first + second;
        totalCost += cost;

        pq.push(cost);  // new combined rope goes back
    }
    return totalCost;
}

int main() {
    int n; cin >> n;
    vector<int> ropes(n);
    for (int i = 0; i < n; i++) cin >> ropes[i];
    cout << minCostRopes(ropes) << "\n";

    /*
     * TC: O(N log N)
     * SC: O(N)
     */
}
