#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
vector<pair<int,int>> adj[MAXN];    // {neighbor, weight}

// ─────────────────────────────────────────────
// PROBLEM 1: SUM OF DISTANCES FROM EVERY NODE
// LC 834 — Sum of Distances in Tree
// ─────────────────────────────────────────────
long long subtree_size[MAXN];
long long down_sum[MAXN];           // sum of dist from v to subtree nodes
long long answer[MAXN];             // final answer for each node

// Pass 1: bottom-up — compute subtree_size and down_sum
void dfs1_sum(int node, int par, int n) {
    subtree_size[node] = 1;
    down_sum[node]     = 0;

    for (auto [child, weight] : adj[node]) {
        if (child == par) continue;

        dfs1_sum(child, node, n);

        subtree_size[node] += subtree_size[child];
        // Every node in child's subtree is 'weight' steps farther from node
        down_sum[node]     += down_sum[child] + (long long)subtree_size[child] * weight;
    }
}

// Pass 2: top-down — propagate parent's answer downward
void dfs2_sum(int node, int par, int n) {
    for (auto [child, weight] : adj[node]) {
        if (child == par) continue;

        // Re-rooting formula:
        // Moving root from node to child:
        //   subtree_size[child] nodes get 'weight' closer
        //   (n - subtree_size[child]) nodes get 'weight' farther
        answer[child] = answer[node]
                      - (long long)subtree_size[child]         * weight
                      + (long long)(n - subtree_size[child])   * weight;

        dfs2_sum(child, node, n);
    }
}

// ─────────────────────────────────────────────
// PROBLEM 2: MAX DEPTH (FARTHEST NODE) FROM EVERY NODE
// Equivalent to: for each node v, find eccentricity
// ─────────────────────────────────────────────
long long down_depth[MAXN];         // farthest going INTO subtree
long long up_depth[MAXN];           // farthest going OUT of subtree
long long farthest[MAXN];           // final answer = max(down, up)

// Pass 1: bottom-up — compute down_depth[]
void dfs1_depth(int node, int par) {
    down_depth[node] = 0;

    for (auto [child, weight] : adj[node]) {
        if (child == par) continue;

        dfs1_depth(child, node);
        down_depth[node] = max(down_depth[node],
                               down_depth[child] + weight);
    }
}

// Pass 2: top-down — propagate up_depth[] downward
void dfs2_depth(int node, int par) {
    farthest[node] = max(down_depth[node], up_depth[node]);

    // Find top two child depths to avoid reusing child's own subtree
    long long best1 = 0, best2 = 0;
    int best1_child = -1;

    for (auto [child, weight] : adj[node]) {
        if (child == par) continue;
        long long d = down_depth[child] + weight;
        if (d >= best1) {
            best2      = best1;
            best1      = d;
            best1_child = child;
        } else if (d > best2) {
            best2 = d;
        }
    }

    for (auto [child, weight] : adj[node]) {
        if (child == par) continue;

        // Use best sibling depth — NOT through this child
        long long sibling_best = (child == best1_child) ? best2 : best1;

        // up_depth[child] = farthest going up through node
        //                 = weight to node + max(up_depth[node], best sibling path)
        up_depth[child] = weight + max(up_depth[node], sibling_best);

        dfs2_depth(child, node);
    }
}

// ─────────────────────────────────────────────
// PROBLEM 3: COUNT OF NODES IN SUBTREE IF RE-ROOTED
// For each node v: if v is root, how many nodes in
// the "subtree" of each of its original-tree-children?
// This is just subtree_size[] from Pass 1 — already solved.
// But also: size of "parent subtree" of v = n - subtree_size[v]
// ─────────────────────────────────────────────

// ─────────────────────────────────────────────
// PROBLEM 4: GENERAL RE-ROOTING TEMPLATE
// dp_down[v] = some aggregate over subtree of v
// dp_up[v]   = contribution from rest of tree to v
// answer[v]  = combine(dp_down[v], dp_up[v])
//
// Example: for each node v as root,
//          find the number of nodes at even depth
// ─────────────────────────────────────────────
long long even_down[MAXN];  // nodes at even depth IN subtree (0-indexed depth from v)
long long odd_down[MAXN];   // nodes at odd  depth IN subtree
long long even_up[MAXN];    // nodes at even depth OUTSIDE subtree
long long odd_up[MAXN];     // nodes at odd  depth OUTSIDE subtree
long long even_answer[MAXN];// if v is root: nodes at even depth = even_down + even_up

void dfs1_even(int node, int par) {
    even_down[node] = 1;    // node itself is at depth 0 (even)
    odd_down[node]  = 0;

    for (auto [child, weight] : adj[node]) {
        if (child == par) continue;

        dfs1_even(child, node);

        // Child's even-depth nodes → become odd from node's perspective
        // Child's odd-depth  nodes → become even from node's perspective
        even_down[node] += odd_down[child];
        odd_down[node]  += even_down[child];
    }
}

void dfs2_even(int node, int par, int n) {
    even_answer[node] = even_down[node] + even_up[node];

    // Recompute prefix/suffix to propagate to each child
    // For efficiency with multiple children, use prefix approach
    int child_count = 0;
    for (auto [child, weight] : adj[node])
        if (child != par) child_count++;

    // Collect children for prefix/suffix computation
    vector<int> children;
    for (auto [child, weight] : adj[node])
        if (child != par) children.push_back(child);

    int m = children.size();
    if (m == 0) return;

    // prefix_even[i] = even_down contribution of children[0..i-1]
    // prefix_odd[i]  = odd_down  contribution of children[0..i-1]
    vector<long long> prefix_even(m+1, 0), prefix_odd(m+1, 0);
    for (int i = 0; i < m; i++) {
        prefix_even[i+1] = prefix_even[i] + odd_down[children[i]];
        prefix_odd[i+1]  = prefix_odd[i]  + even_down[children[i]];
    }

    for (int i = 0; i < m; i++) {
        int child = children[i];

        // even_down[node] WITHOUT child's contribution:
        // node itself (1) + sum of sibling odd_downs + even_up[node]
        long long node_even_without_child =
            1
            + (prefix_even[i] + prefix_even[m] - prefix_even[i+1])
            + even_up[node];

        long long node_odd_without_child =
            (prefix_odd[i] + prefix_odd[m] - prefix_odd[i+1])
            + odd_up[node];

        // From child's perspective: node is at depth 1 (odd)
        // So child's even_up = node's odd-without-child
        //    child's odd_up  = node's even-without-child
        even_up[child] = node_odd_without_child;
        odd_up[child]  = node_even_without_child;

        dfs2_even(child, node, n);
    }
}

// ─────────────────────────────────────────────
// DRIVER
// ─────────────────────────────────────────────
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Build tree (0-indexed, unit weights):
    //        0
    //       / \
    //      1   2
    //     / \
    //    3   4
    int n = 5;

    auto add_edge = [&](int u, int v, int w = 1) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    };

    add_edge(0, 1); add_edge(0, 2);
    add_edge(1, 3); add_edge(1, 4);

    // ── Test 1: Sum of distances ──
    dfs1_sum(0, -1, n);
    answer[0] = down_sum[0];        // root's answer = its down_sum
    dfs2_sum(0, -1, n);

    cout << "=== Sum of Distances from Every Node ===\n";
    cout << "Node | Answer\n";
    for (int i = 0; i < n; i++)
        cout << "  " << i << "  |  " << answer[i] << "\n";
    // Expected: 6 5 9 8 8

    // ── Test 2: Max depth from every node ──
    fill(up_depth, up_depth + n, 0);
    dfs1_depth(0, -1);
    dfs2_depth(0, -1);

    cout << "\n=== Farthest (Max Depth) from Every Node ===\n";
    cout << "Node | Farthest\n";
    for (int i = 0; i < n; i++)
        cout << "  " << i << "  |  " << farthest[i] << "\n";
    // Expected: 2 2 3 3 3

    // ── Test 3: Nodes at even depth for each root ──
    fill(even_up,  even_up  + n, 0LL);
    fill(odd_up,   odd_up   + n, 0LL);
    dfs1_even(0, -1);
    dfs2_even(0, -1, n);

    cout << "\n=== Count of Nodes at Even Depth (if node v is root) ===\n";
    cout << "Node | Even-depth count\n";
    for (int i = 0; i < n; i++)
        cout << "  " << i << "  |  " << even_answer[i] << "\n";
    // Root=0: depth 0(node 0), depth 2(nodes 3,4) → 3
    // Root=1: 0→depth1, 2→depth2, 3→depth1, 4→depth1 → even: {1,2} = 2

    return 0;
}

/* ─────────────────────────────────────────────────────────────────
TIME COMPLEXITY:

  Sum of Distances (both passes):
    Pass 1 (dfs1_sum): O(N) — each node/edge visited once
    Pass 2 (dfs2_sum): O(N) — each node/edge visited once
    Total: O(N)

  Max Depth from Every Node (both passes):
    Pass 1 (dfs1_depth): O(N)
    Pass 2 (dfs2_depth): O(N) — finding top two depths is O(degree)
                                 total across all nodes = O(N)
    Total: O(N)

  Even-depth count re-rooting:
    Pass 1: O(N)
    Pass 2: O(N) — prefix arrays built per node,
                   total size = sum of degrees = O(N)
    Total: O(N)

  Naive approach (re-root and DFS for every node): O(N²)
  Re-rooting saves: O(N²) → O(N)

SPACE COMPLEXITY:

  All approaches:
    O(N) — arrays: subtree_size, down_sum, answer, down_depth,
                   up_depth, farthest, even/odd arrays
    O(N) — adjacency list
    O(H) — recursion stack
    Worst case (chain): O(N) stack space

  Prefix arrays in even-depth pass2:
    O(max_degree) per call, O(N) total across all calls
    ─────────────────────────────────────────────────────────────────
*/
