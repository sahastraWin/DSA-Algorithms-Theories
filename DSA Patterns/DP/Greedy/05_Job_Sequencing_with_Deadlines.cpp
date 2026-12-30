/*
 * Problem: Given N activities each with deadline D[i] and profit P[i],
 * each taking exactly 1 unit of time, schedule activities to
 * MAXIMIZE total profit (each time slot can hold at most 1 activity).
 * Assume time slots are 1, 2, ..., maxDeadline.
 *
 * Input:
 * N = 5
 * Activities: {deadline, profit}
 * {2,100}, {1,19}, {2,27}, {1,25}, {3,15}
 *
 * Output: 142
 * Sort by profit desc: {2,100},{2,27},{1,25},{1,19},{3,15}
 * Take {2,100}: latest free slot <= 2 is slot 2
 * Take {2,27} : latest free slot <= 2 is slot 1
 * Skip {1,25} and {1,19}: slot 1 is already used
 * Take {3,15} : slot 3
 * Total = 100 + 27 + 15 = 142
 *
 * Intuition:
 * - GREEDY: sort by profit descending (take highest profit jobs first)
 * - EXCHANGE ARGUMENT PROOF:
 *   Suppose optimal solution doesn't take a high-profit job X
 *   but takes a lower-profit job Y in same slot.
 *   Swap Y with X → profit increases → contradiction with optimality
 *   So greedy choice (highest profit first) is correct.
 * - For slot assignment: use DSU (Disjoint Set Union) to find
 *   the latest available slot ≤ deadline efficiently: O(α(N)) per query
 * - OR: use a boolean array and scan from deadline down: O(N*D)
 *
 * TC: O(N log N) sort + O(N * D) slot assignment (D = max deadline)
 *     With DSU: O(N log N + N * α(N)) ≈ O(N log N)
 * SC: O(D) for slot array
 */

#include <bits/stdc++.h>
using namespace std;

struct Activity {
    int deadline, profit;
};

// Simple version: O(N * D)
int jobSequencing(vector<Activity>& acts) {
    int n = acts.size();

    // GREEDY: sort by profit descending
    sort(acts.begin(), acts.end(), [](const Activity& a, const Activity& b) {
        return a.profit > b.profit;
    });

    int maxD = 0;
    for (auto& a : acts) maxD = max(maxD, a.deadline);

    vector<bool> slot(maxD + 1, false);  // slot[i] = is time slot i taken?
    int totalProfit = 0, count = 0;

    for (auto& a : acts) {
        // Find latest available slot from deadline down to 1
        for (int t = a.deadline; t >= 1; t--) {
            if (!slot[t]) {
                slot[t] = true;
                totalProfit += a.profit;
                count++;
                break;
            }
        }
    }
    return totalProfit;
}

// DSU version: O(N log N + N * α(N))
struct DSU {
    vector<int> parent;
    DSU(int n) : parent(n + 1) {
        for (int i = 0; i <= n; i++) parent[i] = i;
    }
    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }
    void unite(int x) {
        parent[find(x)] = find(x - 1);  // point to previous slot
    }
};

int jobSequencingDSU(vector<Activity>& acts) {
    int n = acts.size();
    sort(acts.begin(), acts.end(), [](const Activity& a, const Activity& b) {
        return a.profit > b.profit;
    });

    int maxD = 0;
    for (auto& a : acts) maxD = max(maxD, a.deadline);

    DSU dsu(maxD);
    int totalProfit = 0;

    for (auto& a : acts) {
        int slot = dsu.find(a.deadline);  // find latest free slot <= deadline
        if (slot > 0) {
            totalProfit += a.profit;
            dsu.unite(slot);  // mark slot as used, point to slot-1
        }
    }
    return totalProfit;
}

int main() {
    int n; cin >> n;
    vector<Activity> acts(n);
    for (int i = 0; i < n; i++) cin >> acts[i].deadline >> acts[i].profit;
    cout << jobSequencingDSU(acts) << "\n";

    /*
     * TC: O(N log N + N * α(N)) ≈ O(N log N)
     * SC: O(maxDeadline)
     */
}
