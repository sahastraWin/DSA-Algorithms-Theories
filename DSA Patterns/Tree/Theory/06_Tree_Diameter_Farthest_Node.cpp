#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
vector<pair<int,int>> adj[MAXN];   // {neighbor, weight}

// ─────────────────────────────────────────────
// 1. BFS FOR FARTHEST NODE (unweighted or unit weights)
//    Returns {farthest_node, dist_array}
// ─────────────────────────────────────────────
pair<int, vector<int>> bfs_farthest(int start, int n) {
    vector<int> dist(n, -1);
    queue<int> q;

    dist[start] = 0;
    q.push(start);

    int farthest_node = start;

    while (!q.empty()) {
        int node = q.front();
        q.pop();

        for (auto [neighbor, weight] : adj[node]) {
            if (dist[neighbor] == -1) {
                dist[neighbor] = dist[node] + 1;  // unit weight
                q.push(neighbor);
                if (dist[neighbor] > dist[farthest_node])
                    farthest_node = neighbor;
            }
        }
    }
    return {farthest_node, dist};
}

// ─────────────────────────────────────────────
// 2. DFS FOR FARTHEST NODE (weighted edges)
//    Returns {farthest_node, dist_array}
// ─────────────────────────────────────────────
void dfs_farthest(int node, int par, long long d,
                  vector<long long>& dist) {
    dist[node] = d;
    for (auto [neighbor, weight] : adj[node]) {
        if (neighbor != par)
            dfs_farthest(neighbor, node, d + weight, dist);
    }
}

pair<int, vector<long long>> get_farthest(int start, int n) {
    vector<long long> dist(n, -1);
    dfs_farthest(start, -1, 0, dist);

    int farthest_node = start;
    for (int i = 0; i < n; i++)
        if (dist[i] > dist[farthest_node])
            farthest_node = i;

    return {farthest_node, dist};
}

// ─────────────────────────────────────────────
// 3. DIAMETER VIA TWO DFS (weighted)
//    Returns diameter value + the two endpoints
// ─────────────────────────────────────────────
struct DiameterResult {
    long long diameter;
    int endpoint_u;
    int endpoint_v;
    vector<long long> dist_from_u;   // distances from u (one diameter endpoint)
};

DiameterResult diameter_two_dfs(int n) {
    // First DFS from node 0 to find one diameter endpoint
    auto [u, dist0] = get_farthest(0, n);

    // Second DFS from u to find the other endpoint and diameter
    auto [v, dist_u] = get_farthest(u, n);

    return {dist_u[v], u, v, dist_u};
}

// ─────────────────────────────────────────────
// 4. DIAMETER VIA TREE DP (works for weighted too)
//    Returns diameter value
// ─────────────────────────────────────────────
long long global_diameter = 0;

// Returns: longest weighted path going DOWN from node
long long dfs_diameter_dp(int node, int par) {
    long long max1 = 0, max2 = 0;   // top two depths from children

    for (auto [child, weight] : adj[node]) {
        if (child == par) continue;

        long long child_depth = dfs_diameter_dp(child, node) + weight;

        // Maintain top two depths
        if (child_depth >= max1) {
            max2 = max1;
            max1 = child_depth;
        } else if (child_depth > max2) {
            max2 = child_depth;
        }
    }

    // Diameter candidate through this node
    global_diameter = max(global_diameter, max1 + max2);

    return max1;   // return best single direction to parent
}

// ─────────────────────────────────────────────
// 5. FARTHEST DISTANCE FROM EVERY NODE
//    Two-pass DFS: subtree max + parent contribution
//    farthest[v] = max distance from v to any node in tree
// ─────────────────────────────────────────────
long long down[MAXN];      // down[v]  = farthest distance going INTO subtree of v
long long farthest[MAXN];  // farthest[v] = final answer for node v
long long up_dist[MAXN];   // up_dist[v] = farthest going OUT of subtree of v

// Pass 1: compute down[] (farthest within subtree)
void dfs_pass1(int node, int par) {
    down[node] = 0;
    for (auto [child, weight] : adj[node]) {
        if (child == par) continue;
        dfs_pass1(child, node);
        down[node] = max(down[node], down[child] + weight);
    }
}

// Pass 2: compute up_dist[] (farthest going upward)
// up_dist[child] = max distance going through parent and beyond
void dfs_pass2(int node, int par) {
    // Collect all child depths to compute top two
    // (needed because when propagating to child c,
    //  we can't use c's own subtree depth)
    vector<pair<long long,int>> child_depths;  // {depth, child_node}

    for (auto [child, weight] : adj[node]) {
        if (child == par) continue;
        child_depths.push_back({down[child] + weight, child});
    }

    // Sort or just find top two
    long long best1 = 0, best2 = 0;
    int best1_child = -1;

    for (auto [d, c] : child_depths) {
        if (d >= best1) {
            best2 = best1;
            best1 = d;
            best1_child = c;
        } else if (d > best2) {
            best2 = d;
        }
    }

    // Propagate up_dist to each child
    for (auto [child, weight] : adj[node]) {
        if (child == par) continue;

        // Farthest going up through node:
        // = up_dist[node] OR best child depth NOT through 'child'
        long long best_sibling = (child == best1_child) ? best2 : best1;
        up_dist[child] = max(up_dist[node], best_sibling) + weight;

        dfs_pass2(child, node);
    }

    farthest[node] = max(down[node], up_dist[node]);
}

// ─────────────────────────────────────────────
// 6. TREE CENTERS VIA LEAF PEELING
// ─────────────────────────────────────────────
vector<int> find_centers(int n) {
    vector<int> degree(n, 0);
    for (int i = 0; i < n; i++)
        degree[i] = adj[i].size();

    queue<int> leaves;
    for (int i = 0; i < n; i++)
        if (degree[i] == 1) leaves.push(i);  // initial leaves
    if (n == 1) return {0};                   // single node edge case

    int remaining = n;

    while (remaining > 2) {
        int leaf_count = leaves.size();
        remaining -= leaf_count;

        queue<int> next_leaves;
        while (!leaves.empty()) {
            int leaf = leaves.front();
            leaves.pop();

            for (auto [neighbor, weight] : adj[leaf]) {
                degree[neighbor]--;
                if (degree[neighbor] == 1)
                    next_leaves.push(neighbor);
            }
        }
        leaves = next_leaves;
    }

    vector<int> centers;
    while (!leaves.empty()) {
        centers.push_back(leaves.front());
        leaves.pop();
    }
    return centers;
}

// ─────────────────────────────────────────────
// DRIVER
// ─────────────────────────────────────────────
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Build weighted tree (0-indexed):
    //        0
    //       / \
    //    (3)   (1)
    //      1     2
    //    (2)       (4)
    //      3         4
    //    (5)
    //      5
    // Edges: 0-1(3), 0-2(1), 1-3(2), 2-4(4), 3-5(5)

    int n = 6;
    auto add_edge = [&](int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    };
    add_edge(0, 1, 3);
    add_edge(0, 2, 1);
    add_edge(1, 3, 2);
    add_edge(2, 4, 4);
    add_edge(3, 5, 5);

    // ── Test 1: Diameter via Two DFS ──
    DiameterResult res = diameter_two_dfs(n);
    cout << "=== Diameter (Two DFS) ===\n";
    cout << "Diameter     = " << res.diameter   << "\n";  // Expected: 15 (5→3→1→0→2→4 = 5+2+3+1+4=15)
    cout << "Endpoint u   = " << res.endpoint_u << "\n";
    cout << "Endpoint v   = " << res.endpoint_v << "\n";

    // ── Test 2: Diameter via Tree DP ──
    global_diameter = 0;
    dfs_diameter_dp(0, -1);
    cout << "\n=== Diameter (Tree DP) ===\n";
    cout << "Diameter = " << global_diameter << "\n";  // Expected: 15

    // ── Test 3: Farthest from every node ──
    fill(up_dist, up_dist + n, 0);
    dfs_pass1(0, -1);
    dfs_pass2(0, -1);

    cout << "\n=== Farthest Distance from Every Node ===\n";
    cout << "Node | Farthest Distance\n";
    for (int i = 0; i < n; i++)
        cout << "  " << i << "  |  " << farthest[i] << "\n";
    // Node 0: max(down=10, up=0) = 10
    // Node 5: farthest = 15 (to node 4)

    // ── Test 4: Tree Centers ──
    cout << "\n=== Tree Centers ===\n";
    vector<int> centers = find_centers(n);
    cout << "Centers: ";
    for (int c : centers) cout << c << " ";
    cout << "\n";
    // For this tree, center should be node 1

    return 0;
}

/* ─────────────────────────────────────────────────────────────────
TIME COMPLEXITY:

  Two BFS/DFS for Diameter:
    O(N) + O(N) = O(N) — two full traversals

  Tree DP for Diameter:
    O(N) — single DFS, O(1) work per node

  Farthest from Every Node (Two-pass DFS):
    Pass 1 (down[]): O(N)
    Pass 2 (up_dist[], farthest[]): O(N)
    Total: O(N)

  Tree Centers via Leaf Peeling:
    O(N) — each node/edge processed at most once

SPACE COMPLEXITY:

  Two BFS/DFS:
    O(N) — dist[] array + queue/stack
    O(H) — recursion stack for DFS variant

  Tree DP:
    O(H) — recursion stack
    O(N) — adj[] array

  Farthest from Every Node:
    O(N) — down[], up_dist[], farthest[] arrays
    O(N) — child_depths vector across all DFS calls (total)
    O(H) — recursion stack

  Tree Centers:
    O(N) — degree[] array + queue
    ─────────────────────────────────────────────────────────────────
*/
