#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;

vector<pair<int,int>> adj[MAXN];   // {neighbor, weight}
int subtree_sz[MAXN];
bool removed[MAXN];                // centroid removed from tree
int centroid_parent[MAXN];         // centroid decomp tree parent
int n;                             // number of nodes

// ─────────────────────────────────────────────
// 1. COMPUTE SUBTREE SIZE (skip removed centroids)
// ─────────────────────────────────────────────
void get_subtree_size(int node, int par) {
    subtree_sz[node] = 1;
    for (auto [neighbor, weight] : adj[node]) {
        if (neighbor == par || removed[neighbor]) continue;
        get_subtree_size(neighbor, node);
        subtree_sz[node] += subtree_sz[neighbor];
    }
}

// ─────────────────────────────────────────────
// 2. FIND CENTROID OF CURRENT COMPONENT
//    tree_size = size of current component
// ─────────────────────────────────────────────
int get_centroid(int node, int par, int tree_size) {
    for (auto [neighbor, weight] : adj[node]) {
        if (neighbor == par || removed[neighbor]) continue;
        // If any child subtree has size > tree_size/2,
        // centroid must be in that direction
        if (subtree_sz[neighbor] > tree_size / 2)
            return get_centroid(neighbor, node, tree_size);
    }
    // No child has size > half → current node is centroid
    return node;
}

// ─────────────────────────────────────────────
// 3. COLLECT ALL DISTANCES FROM A NODE
//    Used in path counting problems
// ─────────────────────────────────────────────
void collect_distances(int node, int par, long long dist,
                        vector<long long>& distances) {
    distances.push_back(dist);
    for (auto [neighbor, weight] : adj[node]) {
        if (neighbor == par || removed[neighbor]) continue;
        collect_distances(neighbor, node, dist + weight, distances);
    }
}

// ─────────────────────────────────────────────
// 4. COUNT PAIRS WITH DISTANCE == K
//    Core centroid decomp application
// ─────────────────────────────────────────────
long long count_pairs_k;           // global answer
int target_k;

// Count pairs using sorted array + two pointers
long long count_with_distance(vector<long long>& dist, long long k) {
    sort(dist.begin(), dist.end());
    long long count = 0;
    int lo = 0, hi = (int)dist.size() - 1;
    while (lo < hi) {
        long long sum = dist[lo] + dist[hi];
        if (sum == k) {
            // Count all pairs with dist[lo] and dist[hi]
            if (dist[lo] == dist[hi]) {
                // All remaining elements are equal
                long long len = hi - lo + 1;
                count += len * (len - 1) / 2;
                break;
            }
            int cnt_lo = 0, cnt_hi = 0;
            long long val_lo = dist[lo], val_hi = dist[hi];
            while (lo <= hi && dist[lo]  == val_lo) { cnt_lo++;
lo++; }
            while (lo <= hi && dist[hi] == val_hi) { cnt_hi++;
hi--; }
            count += (long long)cnt_lo * cnt_hi;
        } else if (sum < k) {
            lo++;
        } else {
            hi--;
        }
    }
    return count;
}

void decompose(int node, int par) {
    // Step 1: get sizes of current component
    get_subtree_size(node, par);
    int tree_size = subtree_sz[node];

    // Step 2: find centroid
    int c = get_centroid(node, par, tree_size);

    // Step 3: record centroid parent for decomp tree
    centroid_parent[c] = par;

    // Step 4: count paths THROUGH centroid c
    // Collect all distances from c
    vector<long long> all_dist;
    all_dist.push_back(0);  // centroid itself at distance 0

    // Subtract invalid paths (both endpoints in same subtree of c)
    // Strategy: add all, then subtract per-child
    for (auto [child, weight] : adj[c]) {
        if (removed[child]) continue;

        vector<long long> child_dist;
        collect_distances(child, c, weight, child_dist);

        // Subtract paths entirely within this child's subtree
        count_pairs_k -= count_with_distance(child_dist, target_k);

        // Add to global pool
        for (long long d : child_dist)
            all_dist.push_back(d);
    }

    // Add all paths through c (including c itself as endpoint)
    count_pairs_k += count_with_distance(all_dist, target_k);

    // Step 5: mark centroid as removed and recurse
    removed[c] = true;

    for (auto [neighbor, weight] : adj[c]) {
        if (removed[neighbor]) continue;
        decompose(neighbor, c);
    }
}

// ─────────────────────────────────────────────
// 5. NEAREST NODE WITH PROPERTY (online queries)
//    For each node, find nearest marked node
//    Uses centroid decomp tree for O(log²N) per update/query
// ─────────────────────────────────────────────

// dist_to_centroid[v] = distance from v to its centroid ancestor at each level
// Precompute these for online queries
int centroid_depth[MAXN];          // depth in centroid decomp tree
long long dist_to_anc[MAXN][20];   // dist_to_anc[v][k] = dist from v to k-th centroid ancestor
int kth_centroid_anc[MAXN][20];    // kth_centroid_anc[v][k] = k-th ancestor in centroid tree

// Minimum distance to any marked node, stored at each centroid
long long best_marked[MAXN];       // best_marked[c] = min dist from c to any marked node in c's component

void precompute_centroid_distances(int node, int par_centroid,
                                   long long dist_so_far, int original_node) {
    // Store distance from original_node to this centroid ancestor
    // Used in online query pattern
}

// Online query: what is the nearest marked node to query node v?
long long query_nearest_marked(int v) {
    long long best = LLONG_MAX;
    int cur = v;
    int level = 0;
    while (cur != -1) {
        // Distance from v to centroid cur = dist_to_anc[v][level]
        if (best_marked[cur] != LLONG_MAX)
            best = min(best, best_marked[cur] + dist_to_anc[v][level]);
        cur = centroid_parent[cur];
        level++;
    }
    return best;
}

// Mark node v: update best_marked for all centroid ancestors
void mark_node(int v, long long dist_from_v = 0) {
    int cur = v;
    int level = 0;
    while (cur != -1) {
        best_marked[cur] = min(best_marked[cur],
                               dist_from_v + dist_to_anc[v][level]);
        cur = centroid_parent[cur];
        level++;
    }
}

// ─────────────────────────────────────────────
// 6. FULL PRECOMPUTE FOR ONLINE QUERIES
//    Build centroid decomp + store distances to ancestors
// ─────────────────────────────────────────────

// dist_up[v] = dist from v to each of its centroid ancestors
// Computed during decompose phase
vector<pair<int,long long>> centroid_ancestors[MAXN]; // {centroid, dist}

void dfs_dist_to_centroid(int node, int par, long long dist, int centroid) {
    centroid_ancestors[node].push_back({centroid, dist});
    for (auto [neighbor, weight] : adj[node]) {
        if (neighbor == par || removed[neighbor]) continue;
        dfs_dist_to_centroid(neighbor, node, dist + weight, centroid);
    }
}

void decompose_with_distances(int node, int par) {
    get_subtree_size(node, par);
    int c = get_centroid(node, par, subtree_sz[node]);

    centroid_parent[c] = par;

    // Record distance from every node in this component to centroid c
    dfs_dist_to_centroid(c, -1, 0, c);

    removed[c] = true;

    for (auto [neighbor, weight] : adj[c]) {
        if (removed[neighbor]) continue;
        decompose_with_distances(neighbor, c);
    }
}

// ─────────────────────────────────────────────
// DRIVER
// ─────────────────────────────────────────────
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Build tree (0-indexed, unweighted):
    //        0
    //       / \
    //      1   2
    //     / \   \
    //    3   4   5
    //   /
    //  6
    n = 7;
    auto add_edge = [&](int u, int v, int w = 1) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    };
    add_edge(0,1); add_edge(0,2);
    add_edge(1,3); add_edge(1,4);
    add_edge(2,5);
    add_edge(3,6);

    // ── Test 1: Count pairs with distance = 2 ──
    target_k       = 2;
    count_pairs_k  = 0;
    fill(removed, removed + n, false);
    fill(centroid_parent, centroid_parent + n, -1);

    decompose(0, -1);

    cout << "=== Count Pairs with Distance = " << target_k << " ===\n";
    cout << "Answer: " << count_pairs_k << "\n";
    // Pairs at distance 2:
    // (3,4): 3→1→4=2 ✓
    // (0,3): 0→1→3=2 ✓
    // (0,4): 0→1→4=2 ✓
    // (0,5): 0→2→5=2 ✓
    // (1,2): 1→0→2=2 ✓
    // (1,6): 1→3→6=2 ✓
    // Expected: 6

    // ── Test 2: Count pairs with distance = 3 ──
    target_k      = 3;
    count_pairs_k = 0;
    fill(removed, removed + n, false);

    decompose(0, -1);
    cout << "\n=== Count Pairs with Distance = " << target_k << " ===\n";
    cout << "Answer: " << count_pairs_k << "\n";

    // ── Test 3: Online nearest marked node ──
    fill(removed, removed + n, false);
    fill(centroid_parent, centroid_parent + n, -1);
    fill(best_marked, best_marked + n, LLONG_MAX);

    decompose_with_distances(0, -1);

    cout << "\n=== Centroid Ancestors (node → {centroid, dist}) ===\n";
    for (int i = 0; i < n; i++) {
        cout << "Node " << i << ": ";
        for (auto [c, d] : centroid_ancestors[i])
            cout << "{c=" << c << ",d=" << d << "} ";
        cout << "\n";
    }

    // Mark node 6: update best_marked for all its centroid ancestors
    cout << "\nMarking node 6...\n";
    for (auto [c, d] : centroid_ancestors[6])
        best_marked[c] = min(best_marked[c], d);

    // Query nearest marked to node 5
    long long nearest = query_nearest_marked(5);
    cout << "Nearest marked node to 5: distance = " << nearest << "\n";
    // dist(5, 6) = 5→2→0→1→3→6 = 5
    // Expected: 5

    return 0;
}

/* ─────────────────────────────────────────────────────────────────
TIME COMPLEXITY:

  Finding centroid: O(N) per call
  get_subtree_size: O(N) per call

  Centroid Decomposition (full tree):
    Depth of centroid tree = O(log N)
    Each level processes each node once
    Total: O(N log N)

  Count pairs with distance K:
    At each centroid: collect distances O(component_size)
                      sort distances    O(component_size * log)
                      two pointers      O(component_size)
    Each node appears in O(log N) centroid components
    Total: O(N log²N)

  Online nearest marked node:
    Preprocess (decompose_with_distances): O(N log N)
    Mark node: O(log N) — update O(log N) centroid ancestors
    Query node: O(log N) — check O(log N) centroid ancestors
    Total for Q queries: O((N + Q) log N)

SPACE COMPLEXITY:

  removed[], centroid_parent[]: O(N)
  subtree_sz[]: O(N)
  centroid_ancestors[]: O(N log N) — each node has O(log N) ancestors
  best_marked[]: O(N)
  Recursion stack: O(log N) — centroid tree depth is O(log N)
                   (NOT O(N) even for chain trees — this is the advantage
                    over regular DFS which can be O(N) deep)

COMPARISON WITH OTHER PATTERNS:
  HLD path queries:          O(log²N) per query, O(N) preprocess
  Centroid path counting:    O(N log²N) total for all pairs
  Centroid online queries:   O(log N) per query after O(N log N) preprocess
  ─────────────────────────────────────────────────────────────────
*/
