/*
=============================================================================
QUESTION:
    Implement a Disjoint Set Union (DSU/Union-Find) with ROLLBACK capability
    using a stack to record and undo merge operations.
    Apply to:
    1. Online connectivity queries with edge additions and deletions
    2. DSU on a tree (offline queries using DFS + rollback)

INTUITION:
    STANDARD DSU: supports union and find in near O(1) amortized.
    But standard DSU with path compression CANNOT be rolled back, because
    path compression modifies the parent pointers irreversibly.

    DSU WITH ROLLBACK:
      SOLUTION: Use UNION BY RANK only (no path compression).
        - find() becomes O(log n) per call.
        - But each union changes at most 2 values (parent and rank).
        - We can RECORD these 2 changes on a stack.
        - To rollback: pop and restore the recorded values.

    ROLLBACK STACK:
      Each entry records: {pointer_to_value, old_value}.
      After a union, push the changes that were made.
      To undo: pop entries until checkpoint and restore.

    CHECKPOINT / ROLLBACK:
      Before a batch of operations: save = stack.size() (checkpoint).
      To undo that batch: rollback(save) → pop until stack.size() == save.

    APPLICATION — OFFLINE QUERIES WITH DELETIONS:
      Represent time intervals of each edge's existence.
      Build a segment tree over time. Insert each edge into all intervals
      on the time segment tree. Then do DFS on the segment tree:
        At each node: union the edges stored there.
        At each leaf: answer the query at that time.
        On backtrack: rollback all unions done at this node.
      This is the "Link-Cut Tree offline" technique.

TC: union → O(log n) | find → O(log n) | rollback → O(changes made)
SC: O(n + Q) for stack
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

struct DSU_Rollback {
    vector<int> parent, rank_;
    // Stack stores {ptr_to_value, old_value} pairs for rollback
    vector<pair<int*,int>> history;

    DSU_Rollback(int n) : parent(n), rank_(n, 0) {
        for (int i = 0; i < n; i++) parent[i] = i;
    }

    // Find root (no path compression — needed for rollback correctness)
    int find(int x) {
        while (parent[x] != x) x = parent[x];
        return x;
    }

    bool connected(int x, int y) { return find(x) == find(y); }

    // Union by rank with history recording
    bool unite(int x, int y) {
        x = find(x); y = find(y);
        if (x == y) {
            history.push_back({nullptr, 0});   // sentinel: no-op
            return false;
        }
        if (rank_[x] < rank_[y]) swap(x, y);
        // x becomes root (rank[x] >= rank[y])
        history.push_back({&parent[y], parent[y]});  // record parent[y]
        parent[y] = x;
        if (rank_[x] == rank_[y]) {
            history.push_back({&rank_[x], rank_[x]});
            rank_[x]++;
        } else {
            history.push_back({nullptr, 0});  // rank not changed
        }
        return true;
    }

    // Save current state (returns checkpoint)
    int save() { return (int)history.size(); }

    // Rollback to checkpoint
    void rollback(int checkpoint) {
        while ((int)history.size() > checkpoint) {
            auto [ptr, val] = history.back(); history.pop_back();
            if (ptr) *ptr = val;
        }
    }
};

// ─── Application: Offline Queries with Deletions ────────────────
// Segment tree over time, each node stores a list of edges
// active during that time interval
struct SegTreeEdges {
    int n;
    vector<vector<pair<int,int>>> edges;  // edges[node] = list of (u,v)

    SegTreeEdges(int n) : n(n), edges(4 * n) {}

    void add(int v, int l, int r, int ql, int qr, pair<int,int> edge) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) { edges[v].push_back(edge); return; }
        int mid = (l + r) / 2;
        add(2*v, l, mid, ql, qr, edge);
        add(2*v+1, mid+1, r, ql, qr, edge);
    }

    // DFS on time segment tree; answer query at each leaf
    void dfs(int v, int l, int r, DSU_Rollback& dsu, vector<int>& answers) {
        int cp = dsu.save();
        for (auto [u, w] : edges[v]) dsu.unite(u, w);

        if (l == r) {
            // Each leaf = one time step; count components
            int comps = 0;
            // (In practice: answer specific query at time l)
            for (int i = 0; i < (int)dsu.parent.size(); i++)
                if (dsu.find(i) == i) comps++;
            answers[l] = comps;
        } else {
            int mid = (l + r) / 2;
            dfs(2*v, l, mid, dsu, answers);
            dfs(2*v+1, mid+1, r, dsu, answers);
        }
        dsu.rollback(cp);
    }
};

int main() {
    cout << "=== DSU with Rollback ===\n";
    DSU_Rollback dsu(6);  // nodes 0..5

    cout << "Initial: each node is its own set\n";

    int cp0 = dsu.save();

    dsu.unite(0, 1);
    dsu.unite(2, 3);
    cout << "After unite(0,1) and unite(2,3):\n";
    cout << "  connected(0,1) = " << dsu.connected(0, 1) << "\n"; // 1
    cout << "  connected(0,2) = " << dsu.connected(0, 2) << "\n"; // 0

    int cp1 = dsu.save();
    dsu.unite(0, 2);
    cout << "After unite(0,2):\n";
    cout << "  connected(0,3) = " << dsu.connected(0, 3) << "\n"; // 1

    dsu.rollback(cp1);
    cout << "After rollback to cp1:\n";
    cout << "  connected(0,2) = " << dsu.connected(0, 2) << "\n"; // 0
    cout << "  connected(0,1) = " << dsu.connected(0, 1) << "\n"; // 1

    dsu.rollback(cp0);
    cout << "After full rollback:\n";
    cout << "  connected(0,1) = " << dsu.connected(0, 1) << "\n"; // 0

    cout << "\n=== Offline DSU: Component Count over Time ===\n";
    // Edges present during time intervals:
    // edge(0,1): times [0,3], edge(2,3): times [1,4], edge(0,2): times [2,2]
    int T = 5;  // time steps 0..4
    DSU_Rollback dsu2(4);
    SegTreeEdges sgt(T);

    sgt.add(1, 0, T-1, 0, 3, {0, 1});
    sgt.add(1, 0, T-1, 1, 4, {2, 3});
    sgt.add(1, 0, T-1, 2, 2, {0, 2});

    vector<int> answers(T, 0);
    sgt.dfs(1, 0, T-1, dsu2, answers);

    cout << "Component counts at each time step:\n";
    for (int t = 0; t < T; t++)
        cout << "  t=" << t << ": " << answers[t] << " components\n";
    // t=0: {0,1},{2},{3} = 3 components
    // t=1: {0,1},{2,3} = 3 components
    // t=2: {0,1,2,3} = 2 components (+ 0-2 edge connects the two pairs)
    // t=3: {0,1},{2,3} = 3
    // t=4: {2,3},{0},{1} = 3

    return 0;
}
