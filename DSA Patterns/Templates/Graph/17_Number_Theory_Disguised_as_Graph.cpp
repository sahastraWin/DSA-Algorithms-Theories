/*
===========================================================
PROBLEM:
Some problems that look like number theory are actually
disguised graph problems — connect numbers based on
mathematical relationships, then use graph algorithms.

Problems covered:
  1. Find all numbers connected via GCD > 1 — count components
  2. Smallest string with swaps (union connected indices)
  3. Similar string groups (graph of similar strings)
  4. Number of operations to make network connected

KEY PATTERNS:
  - Nodes = numbers or positions
  - Edge exists when: GCD(a,b) > 1, or some math condition holds
  - Then: connected components, BFS/DFS, union-find

===========================================================
INTUITION (How to think):
- When the problem says "a and b can be grouped/swapped/
  connected if [some condition on their VALUES]" →
  think graph where numbers are nodes.
- GCD connection: two numbers share a common factor → edge.
  Optimization: for each number, find all prime factors.
  Two numbers are connected if they share ANY prime factor.
  Use DSU: for each number, union it with its prime factors
  (treat primes as extra nodes).
- Sorting: once indices are in same DSU component, sort the
  characters at those indices → optimal arrangement.
- Key insight: don't draw edges between all pairs O(n²);
  instead, connect through prime factors O(n * sqrt(n)).

===========================================================
TIME  COMPLEXITY:
  - Component via primes: O(N * sqrt(maxVal)) or O(N * log(maxVal))
  - With DSU + path compression: nearly O(N * α(N))
SPACE COMPLEXITY: O(N + maxVal) — DSU arrays
===========================================================
*/

#include <bits/stdc++.h>
using namespace std;

// ========== DSU ==========
struct DSU {
    vector<int> parent, rank_;
    DSU(int n) : parent(n), rank_(n, 0) {
        for (int i = 0; i < n; i++) parent[i] = i;
    }
    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }
    void unite(int u, int v) {
        int pu = find(u), pv = find(v);
        if (pu == pv) return;
        if (rank_[pu] < rank_[pv]) swap(pu, pv);
        parent[pv] = pu;
        if (rank_[pu] == rank_[pv]) rank_[pu]++;
    }
    bool connected(int u, int v) { return find(u) == find(v); }
};

// ========== 1. CONNECT NUMBERS WITH SHARED PRIME FACTOR ==========
// Count connected components where numbers sharing a prime factor are connected
int countGCDComponents(vector<int>& nums) {
    int n = nums.size();
    int maxVal = *max_element(nums.begin(), nums.end());
    DSU dsu(maxVal + 1); // treat each prime as a node too

    for (int i = 0; i < n; i++) {
        int x = nums[i];
        // Find all prime factors of x, union x with each factor
        for (int p = 2; p * p <= x; p++) {
            if (x % p == 0) {
                dsu.unite(nums[i], p); // connect number to its prime factor
                while (x % p == 0) x /= p;
            }
        }
        if (x > 1) dsu.unite(nums[i], x); // remaining prime factor
    }

    // Count distinct components among nums[]
    set<int> roots;
    for (int i = 0; i < n; i++) roots.insert(dsu.find(nums[i]));
    return roots.size();
}

// ========== 2. SMALLEST STRING WITH SWAPS ==========
// Given pairs of indices that can be swapped (any number of times),
// return lexicographically smallest string
string smallestStringWithSwaps(string s, vector<pair<int,int>>& pairs) {
    int n = s.size();
    DSU dsu(n);

    for (auto& [u, v] : pairs) dsu.unite(u, v);

    // Group indices by component
    unordered_map<int, vector<int>> groups;
    for (int i = 0; i < n; i++) groups[dsu.find(i)].push_back(i);

    string result = s;
    for (auto& [root, indices] : groups) {
        // Collect characters at these indices, sort them
        vector<char> chars;
        for (int idx : indices) chars.push_back(s[idx]);
        sort(chars.begin(), chars.end());
        sort(indices.begin(), indices.end());
        // Assign sorted chars back to sorted indices
        for (int i = 0; i < (int)indices.size(); i++)
            result[indices[i]] = chars[i];
    }
    return result;
}

// ========== 3. SIMILAR STRING GROUPS ==========
// Two strings are similar if one can be obtained from other by swapping 2 chars
// Count groups (connected components)
bool areSimilar(const string& a, const string& b) {
    int diff = 0, n = a.size();
    vector<int> diffPos;
    for (int i = 0; i < n; i++) {
        if (a[i] != b[i]) {
            diff++;
            diffPos.push_back(i);
            if (diff > 2) return false;
        }
    }
    if (diff == 0) return true;
    if (diff == 2)
        return a[diffPos[0]] == b[diffPos[1]] && a[diffPos[1]] == b[diffPos[0]];
    return false;
}

int numSimilarGroups(vector<string>& strs) {
    int n = strs.size();
    DSU dsu(n);

    for (int i = 0; i < n; i++)
        for (int j = i+1; j < n; j++)
            if (areSimilar(strs[i], strs[j]))
                dsu.unite(i, j);

    set<int> roots;
    for (int i = 0; i < n; i++) roots.insert(dsu.find(i));
    return roots.size();
}

// ========== 4. MAKE NETWORK CONNECTED ==========
// n computers, connections list. Find min cables to reconnect all.
// Need at least n-1 connections total. Extra cables can be redistributed.
int makeConnected(int n, vector<pair<int,int>>& connections) {
    if ((int)connections.size() < n - 1) return -1; // impossible

    DSU dsu(n);
    int components = n;

    for (auto& [u, v] : connections) {
        if (!dsu.connected(u, v)) {
            dsu.unite(u, v);
            components--;
        }
    }
    return components - 1; // need (components-1) cables to connect all
}

int main() {
    // GCD components
    vector<int> nums = {4, 6, 15, 35};
    cout << "GCD components: " << countGCDComponents(nums) << "\n";
    // 4(2²), 6(2·3), 15(3·5), 35(5·7)
    // 4-6 (share 2), 6-15 (share 3), 15-35 (share 5) → all 1 component

    // Smallest string with swaps
    string s = "dcab";
    vector<pair<int,int>> pairs = {{0,3},{1,2}};
    cout << "Smallest string: " << smallestStringWithSwaps(s, pairs) << "\n";

    // Similar string groups
    vector<string> strs = {"tars","rats","arts","star"};
    cout << "Similar groups: " << numSimilarGroups(strs) << "\n";

    // Make network connected
    vector<pair<int,int>> conns = {{0,1},{0,2},{1,2}};
    cout << "Min cables: " << makeConnected(4, conns) << "\n";

    return 0;
}
