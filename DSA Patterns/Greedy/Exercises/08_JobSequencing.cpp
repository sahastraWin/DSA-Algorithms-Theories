/*
=============================================================================
        GREEDY PATTERN 8: JOB SEQUENCING WITH DEADLINES
=============================================================================
INTUITION:
  n jobs, each with a profit and a deadline. Each job takes 1 unit of time.
  Maximize total profit by scheduling at most one job per time slot,
  with each job done on or BEFORE its deadline.

  GREEDY CHOICE: sort jobs by PROFIT descending. For each job, schedule
  it as LATE as possible (latest available slot <= its deadline).

  WHY LATEST POSSIBLE? Keeps earlier slots free for other high-profit jobs
  with tighter deadlines.

  DSU OPTIMIZATION:
    Instead of linear scan for free slot, use DSU:
    parent[slot] = next available slot at or before 'slot'.
    After scheduling, union(slot, slot-1) so find(slot) returns slot-1 next time.

  Naive:  TC: O(n^2), SC: O(maxDeadline)
  DSU:    TC: O(n log n), SC: O(maxDeadline)
*/

#include <bits/stdc++.h>
using namespace std;

// Naive version
pair<int,int> jobSequencing(vector<tuple<int,int,int>>& jobs) {
    // jobs: (profit, id, deadline)
    sort(jobs.begin(), jobs.end(), greater<>());

    int maxDeadline = 0;
    for (auto& [p, id, d] : jobs) maxDeadline = max(maxDeadline, d);

    vector<int> slot(maxDeadline + 1, -1);
    int totalProfit = 0, count = 0;

    for (auto& [p, id, d] : jobs) {
        for (int t = d; t >= 1; t--) {
            if (slot[t] == -1) {
                slot[t] = id;
                totalProfit += p;
                count++;
                break;
            }
        }
    }
    return {count, totalProfit};
}

// DSU-optimized version
pair<int,int> jobSequencingDSU(vector<tuple<int,int,int>>& jobs) {
    sort(jobs.begin(), jobs.end(), greater<>());
    int maxD = 0;
    for (auto& [p, id, d] : jobs) maxD = max(maxD, d);

    vector<int> parent(maxD + 1);
    iota(parent.begin(), parent.end(), 0);

    function<int(int)> findSlot = [&](int x) -> int {
        return parent[x] == x ? x : parent[x] = findSlot(parent[x]);
    };

    int totalProfit = 0, count = 0;
    for (auto& [p, id, d] : jobs) {
        int slot = findSlot(d);
        if (slot == 0) continue;
        totalProfit += p;
        count++;
        parent[slot] = slot - 1;
    }
    return {count, totalProfit};
}

int main() {
    // (profit, id, deadline)
    vector<tuple<int,int,int>> jobs  = {{100,1,2},{19,2,1},{27,3,2},{25,4,1},{15,5,3}};
    vector<tuple<int,int,int>> jobs2 = {{100,1,2},{19,2,1},{27,3,2},{25,4,1},{15,5,3}};

    auto [cnt,  profit]  = jobSequencing(jobs);
    auto [cnt2, profit2] = jobSequencingDSU(jobs2);

    cout << "Naive  — Jobs done: " << cnt  << ", Profit: " << profit  << "\n"; // 2, 127
    cout << "DSU    — Jobs done: " << cnt2 << ", Profit: " << profit2 << "\n"; // 2, 127

    return 0;
}
