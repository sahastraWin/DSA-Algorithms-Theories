/*
=============================================================================
        GREEDY PATTERN 12: MATROID INTERSECTION — Framework
=============================================================================
INTUITION:
  A MATROID is a mathematical structure (E, I) where:
    E = ground set of elements.
    I = collection of "independent" subsets.
  Satisfying:
    (1) Empty set is independent.
    (2) Subsets of independent sets are independent.
    (3) Exchange property: if |A| < |B|, some element of B can be added to A.

  KEY THEOREM: Greedy algorithms work on matroids.
    To maximize weight, sort elements by weight descending.
    Greedily add each element if the result stays independent.
    This gives the globally optimal solution.

  COMMON MATROIDS:
    - Graphic matroid: independent = acyclic subsets (Kruskal uses this)
    - Uniform matroid: any set of size <= k is independent
    - Partition matroid: at most ki elements from group i

  Greedy on matroid: TC: O(n log n + n * independence_check)
  SC: O(n)
*/

#include <bits/stdc++.h>
using namespace std;

// UNIFORM MATROID: any set of size <= k is independent
struct UniformMatroid {
    int k;
    UniformMatroid(int k) : k(k) {}
    bool isIndependent(vector<int>& S) { return (int)S.size() <= k; }
};

// PARTITION MATROID: ground set partitioned into groups,
// at most limit[g] elements from group g are independent
struct PartitionMatroid {
    vector<int> group;
    vector<int> limit;
    int numGroups;
    PartitionMatroid(vector<int>& g, vector<int>& lim)
        : group(g), limit(lim), numGroups(lim.size()) {}
    bool canAdd(vector<int>& selected, int elem) {
        int g = group[elem];
        int cnt = count_if(selected.begin(), selected.end(),
                           [&](int e){ return group[e] == g; });
        return cnt < limit[g];
    }
};

// Generic greedy on a matroid (maximize weight subject to independence)
vector<int> matroidGreedy(int n, vector<int>& weights,
                           function<bool(vector<int>&, int)> canAdd) {
    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(),
         [&](int a, int b){ return weights[a] > weights[b]; });

    vector<int> selected;
    for (int idx : order)
        if (canAdd(selected, idx))
            selected.push_back(idx);
    return selected;
}

int main() {
    // 6 elements in 2 groups: group 0 = {0,1,2}, group 1 = {3,4,5}
    // Limits: group 0 -> 2 items, group 1 -> 1 item
    vector<int> grp = {0,0,0,1,1,1};
    vector<int> lim = {2, 1};
    vector<int> wts = {10, 8, 6, 9, 7, 5};

    PartitionMatroid pm(grp, lim);
    auto sel = matroidGreedy(6, wts, [&](vector<int>& s, int e){ return pm.canAdd(s, e); });

    cout << "Selected (partition matroid): ";
    int totalW = 0;
    for (int idx : sel) {
        cout << idx << "(w=" << wts[idx] << ") ";
        totalW += wts[idx];
    }
    cout << "total=" << totalW << "\n"; // Expected: elements 0,1 from grp0 and 3 from grp1 = 27

    return 0;
}
