#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;
const int LOG  = 20;

vector<pair<int,int>> adj[MAXN];   // {neighbor, weight}
int in_time[MAXN];
int depth_node[MAXN];
long long dist_root[MAXN];         // weighted distance from root
int up[MAXN][LOG];                 // binary lifting table
int timer_vt = 0;
int n;

// Virtual tree adjacency list (rebuilt per query)
vector<pair<int,long long>> vt_adj[MAXN]; // {child, edge_weight}
bool is_special[MAXN];             // is node special for current query

// ─────────────────────────────────────────────
// 1. PREPROCESS: DFS + BINARY LIFTING
// ─────────────────────────────────────────────
void dfs_preprocess(int node, int par, int d, long long dist) {
    in_time[node]   = timer_vt++;
    depth_node[node] = d;
    dist_root[node]  = dist;
    up[node][0]      = (par == -1) ? node : par;  // root points to itself

    for (int k = 1; k < LOG; k++)
        up[node][k] = up[up[node][k-1]][k-1];

    for (auto [neighbor, weight] : adj[node]) {
        if (neighbor == par) continue;
        dfs_preprocess(neighbor, node, d + 1, dist + weight);
    }
}

// ─────────────────────────────────────────────
// 2. LCA VIA BINARY LIFTING
// ─────────────────────────────────────────────
int lca(int u, int v) {
    if (depth_node[u] < depth_node[v]) swap(u, v);
    int diff = depth_node[u] - depth_node[v];
    for (int k = 0; k < LOG; k++)
        if ((diff >> k) & 1) u = up[u][k];
    if (u == v) return u;
    for (int k = LOG-1; k >= 0; k--)
        if (up[u][k] != up[v][k]) { u = up[u][k]; v = up[v][k]; }
    return up[u][0];
}

// Distance between two nodes in original tree
long long dist_between(int u, int v) {
    return dist_root[u] + dist_root[v] - 2 * dist_root[lca(u, v)];
}

// ─────────────────────────────────────────────
// 3. BUILD VIRTUAL TREE
//    special[] = list of special nodes for this query
//    Returns list of nodes in virtual tree
// ─────────────────────────────────────────────
vector<int> build_virtual_tree(vector<int>& special) {
    // Step 1: Sort special nodes by DFS in-time
    sort(special.begin(), special.end(), [](int a, int b) {
        return in_time[a] < in_time[b];
    });

    // Step 2: Remove duplicates
    special.erase(unique(special.begin(), special.end()), special.end());

    int k = special.size();
    if (k == 0) return {};

    // Step 3: Collect all virtual tree nodes
    // = special nodes + LCAs of consecutive special nodes in sorted order
    vector<int> vt_nodes = special;
    for (int i = 0; i + 1 < k; i++)
        vt_nodes.push_back(lca(special[i], special[i+1]));

    // Always include LCA of all special nodes (= LCA of first and last)
    vt_nodes.push_back(lca(special[0], special[k-1]));

    // Step 4: Sort + deduplicate virtual tree nodes by in-time
    sort(vt_nodes.begin(), vt_nodes.end(), [](int a, int b) {
        return in_time[a] < in_time[b];
    });
    vt_nodes.erase(unique(vt_nodes.begin(), vt_nodes.end()), vt_nodes.end());

    // Step 5: Clear old virtual tree adjacency
    for (int v : vt_nodes) vt_adj[v].clear();

    // Step 6: Build virtual tree using stack
    // Stack maintains current root-to-node path in virtual tree
    stack<int> st;
    st.push(vt_nodes[0]);  // push virtual root (smallest in-time = highest node)

    for (int i = 1; i < (int)vt_nodes.size(); i++) {
        int v = vt_nodes[i];
        int l = lca(v, st.top());

        if (l != st.top()) {
            // Finalize edges while stack top is below l
            while (st.size() > 1) {
                int top = st.top();
                st.pop();
                int new_top = st.top();

                if (depth_node[new_top] <= depth_node[l]) {
                    // Add edge: l → top (or new_top → top)
                    if (new_top != l) {
                        // l is between new_top and top
                        long long w = dist_between(l, top);
                        vt_adj[l].push_back({top, w});
                        st.push(l);
                    } else {
                        long long w = dist_between(new_top, top);
                        vt_adj[new_top].push_back({top, w});
                    }
                    break;
                } else {
                    long long w = dist_between(new_top, top);
                    vt_adj[new_top].push_back({top, w});
                }
            }
            if (st.top() != l) {
                long long w = dist_between(l, st.top());
                // Avoid duplicate: check if l already in stack
                int top_save = st.top();
                st.pop();
                long long ww = dist_between(l, top_save);
                vt_adj[l].push_back({top_save, ww});
                st.push(l);
            }
        }
        st.push(v);
    }

    // Drain remaining stack
    while (st.size() > 1) {
        int top = st.top(); st.pop();
        long long w = dist_between(st.top(), top);
        vt_adj[st.top()].push_back({top, w});
    }

    return vt_nodes;
}

// ─────────────────────────────────────────────
// 4. CLEAN VIRTUAL TREE BUILD (simpler version)
//    Stack-based, well-tested implementation
// ─────────────────────────────────────────────
vector<int> vt_nodes_clean;
vector<pair<int,long long>> vt_adj_clean[MAXN];

void add_virtual_edge(int parent, int child) {
    long long w = dist_between(parent, child);
    vt_adj_clean[parent].push_back({child, w});
}

vector<int> build_vt_clean(vector<int> special) {
    // Sort by in-time
    sort(special.begin(), special.end(), [](int a, int b){
        return in_time[a] < in_time[b];
    });
    special.erase(unique(special.begin(), special.end()), special.end());

    int k = special.size();
    if (k == 0) return {};

    // Collect all nodes: special + adjacent LCAs
    vector<int> all_nodes = special;
    for (int i = 0; i + 1 < k; i++)
        all_nodes.push_back(lca(special[i], special[i+1]));

    sort(all_nodes.begin(), all_nodes.end(), [](int a, int b){
        return in_time[a] < in_time[b];
    });
    all_nodes.erase(unique(all_nodes.begin(), all_nodes.end()), all_nodes.end());

    // Clear adjacency
    for (int v : all_nodes) vt_adj_clean[v].clear();

    // Build with stack
    vector<int> stk;
    stk.push_back(all_nodes[0]);

    for (int i = 1; i < (int)all_nodes.size(); i++) {
        int v = all_nodes[i];
        int l = lca(v, stk.back());

        // Pop nodes that are below l
        while (stk.size() >= 2 &&
               depth_node[stk[stk.size()-2]] >= depth_node[l]) {
            add_virtual_edge(stk[stk.size()-2], stk.back());
            stk.pop_back();
        }

        if (stk.back() != l) {
            add_virtual_edge(l, stk.back());
            stk.pop_back();
            stk.push_back(l);
        }

        stk.push_back(v);
    }

    // Drain stack
    while (stk.size() >= 2) {
        int top = stk.back(); stk.pop_back();
        add_virtual_edge(stk.back(), top);
    }

    return all_nodes;
}

// ─────────────────────────────────────────────
// 5. DP ON VIRTUAL TREE
//    Problem: Minimum edges to connect all special nodes
//    (minimum Steiner tree on virtual tree)
// ─────────────────────────────────────────────
long long dp_min_connect(int node, int vt_root) {
    long long cost = 0;
    int child_count_contributing = 0;

    for (auto [child, edge_w] : vt_adj_clean[node]) {
        long long child_cost = dp_min_connect(child, vt_root);

        // Include this subtree if child is special OR
        // it has special nodes under it (child_cost > 0 signals this)
        if (is_special[child] || child_cost > 0) {
            cost += child_cost + edge_w;
            child_count_contributing++;
        }
    }

    return cost;
}

// ─────────────────────────────────────────────
// 6. DP ON VIRTUAL TREE
//    Problem: For each special node, find sum of
//    distances to ALL other special nodes
// ─────────────────────────────────────────────
long long vt_subtree_size[MAXN];   // count of special nodes in virtual subtree
long long vt_subtree_dist[MAXN];   // sum of dist from vt_node to special nodes below

void dfs_vt_sum(int node, int par) {
    vt_subtree_size[node] = is_special[node] ? 1 : 0;
    vt_subtree_dist[node] = 0;

    for (auto [child, edge_w] : vt_adj_clean[node]) {
        if (child == par) continue;
        dfs_vt_sum(child, node);

        // All special nodes in child's subtree are edge_w farther from node
        vt_subtree_dist[node] += vt_subtree_dist[child]
                               + edge_w * vt_subtree_size[child];
        vt_subtree_size[node] += vt_subtree_size[child];
    }
}

// ─────────────────────────────────────────────
// DRIVER
// ─────────────────────────────────────────────
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Build original tree (0-indexed, weighted):
    //              0
    //           /     \
    //         (2)     (3)
    //          1       2
    //        /   \   /   \
    //      (1)  (2)(1)   (4)
    //       3    4  5     6
    //      / \       \
    //    (1)(1)      (2)
    //     7   8       9
    n = 10;
    auto add_edge = [&](int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    };
    add_edge(0,1,2); add_edge(0,2,3);
    add_edge(1,3,1); add_edge(1,4,2);
    add_edge(2,5,1); add_edge(2,6,4);
    add_edge(3,7,1); add_edge(3,8,1);
    add_edge(5,9,2);

    // Preprocess
    dfs_preprocess(0, -1, 0, 0);

    cout << "=== Preprocessing Results ===\n";
    cout << "Node | in_time | depth | dist_from_root\n";
    for (int i = 0; i < n; i++)
        cout << "  " << i << "  |    " << in_time[i]
             << "    |   " << depth_node[i]
             << "   |    " << dist_root[i] << "\n";

    // ── Query 1: Special nodes = {3, 5, 9} ──
    vector<int> special1 = {3, 5, 9};
    fill(is_special, is_special + n, false);
    for (int v : special1) is_special[v] = true;

    vector<int> vt1 = build_vt_clean(special1);

    cout << "\n=== Virtual Tree for {3, 5, 9} ===\n";
    cout << "Virtual tree nodes: ";
    for (int v : vt1) cout << v << " ";
    cout << "\n";

    cout << "Virtual tree edges (parent → child : weight):\n";
    for (int v : vt1)
        for (auto [c, w] : vt_adj_clean[v])
            cout << "  " << v << " → " << c << " : " << w << "\n";

    // DP: minimum cost to connect all special nodes
    long long min_cost = dp_min_connect(vt1[0], vt1[0]);
    cout << "Min cost to connect {3,5,9}: " << min_cost << "\n";
    // Path: 3→1→0→2→5→9
    // dist(0,3)=3, dist(0,5)=4, dist(5,9)=2
    // Virtual tree edges: 0→3(3), 0→5(4), 5→9(2)
    // But we only need edges that connect all: 0→3 + 0→5→9 = 3+4+2=9
    // Actually min Steiner = use all edges in virtual tree = 3+4+2=9

    // DP: sum of distances from virtual root to all special nodes
    dfs_vt_sum(vt1[0], -1);
    cout << "Sum of distances from vt_root(" << vt1[0] << ") to special nodes: "
         << vt_subtree_dist[vt1[0]] << "\n";

    // ── Query 2: Special nodes = {7, 8, 6} ──
    vector<int> special2 = {7, 8, 6};
    fill(is_special, is_special + n, false);
    for (int v : special2) is_special[v] = true;

    vector<int> vt2 = build_vt_clean(special2);

    cout << "\n=== Virtual Tree for {7, 8, 6} ===\n";
    cout << "Virtual tree nodes: ";
    for (int v : vt2) cout << v << " ";
    cout << "\n";
    cout << "Virtual tree edges (parent → child : weight):\n";
    for (int v : vt2)
        for (auto [c, w] : vt_adj_clean[v])
            cout << "  " << v << " → " << c << " : " << w << "\n";

    long long min_cost2 = dp_min_connect(vt2[0], vt2[0]);
    cout << "Min cost to connect {7,8,6}: " << min_cost2 << "\n";

    return 0;
}

/* ─────────────────────────────────────────────────────────────────
TIME COMPLEXITY:

  Preprocessing (once per tree):
    DFS for in_time, depth, dist_root: O(N)
    Binary lifting table:              O(N log N)
    Total preprocess:                  O(N log N)

  Build Virtual Tree (per query):
    Sort K special nodes by in_time:   O(K log K)
    Compute K-1 pairwise LCAs:         O(K log N) each LCA is O(log N)
    Sort + deduplicate all nodes:       O(K log K)
    Stack-based build:                  O(K)
    Total per query:                    O(K log N)

  DP on Virtual Tree (per query):
    Virtual tree has O(K) nodes and O(K) edges
    Any DFS/DP on it:                  O(K)

  Total for Q queries:
    O(N log N + Q × K log N)
    vs naive O(N log N + Q × N)
    Savings when K << N: massive

SPACE COMPLEXITY:

  Preprocessing arrays: O(N log N) for binary lifting table
  Virtual tree per query: O(K) nodes, O(K) edges
  vt_adj_clean[]: O(N) — reused per query (cleared at start)
  Recursion stack for VT DP: O(K)
  ─────────────────────────────────────────────────────────────────
*/
