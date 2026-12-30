#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;

vector<int> adj[MAXN];
int color[MAXN];                  // color/value of each node
int subtree_sz[MAXN];
int heavy_child_sack[MAXN];       // heavy child for DSU on trees
int answer[MAXN];                 // most frequent color in subtree of v

// ─────────────────────────────────────────────
// TECHNIQUE 1: SMALL-TO-LARGE SET MERGING
// Problem: For each node, find count of distinct
//          colors in its subtree
// ─────────────────────────────────────────────
// Each node owns a set of colors in its subtree
// We store pointers to sets to enable O(1) swap
set<int>* color_set[MAXN];
int distinct_count[MAXN];         // distinct colors in subtree of v

void dfs_small_large(int node, int par) {
    // Initialize with own color
    color_set[node] = new set<int>();
    color_set[node]->insert(color[node]);

    for (int neighbor : adj[node]) {
        if (neighbor == par) continue;

        dfs_small_large(neighbor, node);

        // Merge smaller into larger
        if (color_set[node]->size() < color_set[neighbor]->size())
            swap(color_set[node], color_set[neighbor]);

        // Insert all elements from smaller (neighbor) into larger (node)
        for (int c : *color_set[neighbor])
            color_set[node]->insert(c);

        delete color_set[neighbor];     // free smaller set
        color_set[neighbor] = nullptr;
    }

    distinct_count[node] = color_set[node]->size();
}

// ─────────────────────────────────────────────
// TECHNIQUE 1B: SMALL-TO-LARGE WITH FREQUENCY MAP
// Problem: For each node, find most frequent color
//          in its subtree
// ─────────────────────────────────────────────
// Store {color → frequency} map per node
// Swap maps when merging (O(1) swap via pointer)
map<int,int>* freq_map[MAXN];
int most_freq_color[MAXN];

void dfs_freq_merge(int node, int par) {
    freq_map[node] = new map<int,int>();
    (*freq_map[node])[color[node]] = 1;
    int cur_max_freq  = 1;
    int cur_max_color = color[node];

    for (int neighbor : adj[node]) {
        if (neighbor == par) continue;

        dfs_freq_merge(neighbor, node);

        // Merge smaller map into larger map
        if (freq_map[node]->size() < freq_map[neighbor]->size()) {
            swap(freq_map[node], freq_map[neighbor]);
            // Recompute cur_max from new (larger) map
            cur_max_freq  = 0;
            cur_max_color = -1;
            for (auto& [c, f] : *freq_map[node]) {
                if (f > cur_max_freq || (f == cur_max_freq && c < cur_max_color)) {
                    cur_max_freq  = f;
                    cur_max_color = c;
                }
            }
        }

        // Merge neighbor's map into node's map
        for (auto& [c, f] : *freq_map[neighbor]) {
            (*freq_map[node])[c] += f;
            int new_freq = (*freq_map[node])[c];
            if (new_freq > cur_max_freq ||
               (new_freq == cur_max_freq && c < cur_max_color)) {
                cur_max_freq  = new_freq;
                cur_max_color = c;
            }
        }

        delete freq_map[neighbor];
        freq_map[neighbor] = nullptr;
    }

    most_freq_color[node] = cur_max_color;
}

// ─────────────────────────────────────────────
// TECHNIQUE 2: DSU ON TREES (SACK ALGORITHM)
// Problem: For each node v, find most frequent
//          color in subtree of v
// Time: O(N log N), cleaner than set merging
// ─────────────────────────────────────────────

// Global frequency tracking
int global_freq[MAXN];            // global_freq[c] = current count of color c
int max_freq_global = 0;          // current maximum frequency
int sack_answer[MAXN];            // sack_answer[v] = most frequent color

// DFS 1: compute subtree sizes + heavy children
void dfs1_sack(int node, int par) {
    subtree_sz[node]        = 1;
    heavy_child_sack[node]  = -1;
    int max_sz = 0;

    for (int neighbor : adj[node]) {
        if (neighbor == par) continue;
        dfs1_sack(neighbor, node);
        subtree_sz[node] += subtree_sz[neighbor];
        if (subtree_sz[neighbor] > max_sz) {
            max_sz                  = subtree_sz[neighbor];
            heavy_child_sack[node]  = neighbor;
        }
    }
}

// Add or remove entire subtree from global frequency map
// val = +1 to add, -1 to remove
void update_subtree(int node, int par, int val) {
    // Update frequency of this node's color
    global_freq[color[node]] += val;
    if (val == 1)
        max_freq_global = max(max_freq_global, global_freq[color[node]]);

    for (int neighbor : adj[node]) {
        if (neighbor == par) continue;
        update_subtree(neighbor, node, val);
    }
}

// Main DSU on trees DFS
// keep = true  → don't erase this subtree's contribution after done
// keep = false → erase after computing answer (light child)
void dfs_sack(int node, int par, bool keep) {
    // Step 1: Process light children (keep=false → they get erased)
    for (int neighbor : adj[node]) {
        if (neighbor == par || neighbor == heavy_child_sack[node]) continue;
        dfs_sack(neighbor, node, false);
    }

    // Step 2: Process heavy child (keep=true → its data persists)
    if (heavy_child_sack[node] != -1)
        dfs_sack(heavy_child_sack[node], node, true);

    // Step 3: Add current node's color
    global_freq[color[node]]++;
    max_freq_global = max(max_freq_global, global_freq[color[node]]);

    // Step 4: Add contributions of all light children's subtrees
    for (int neighbor : adj[node]) {
        if (neighbor == par || neighbor == heavy_child_sack[node]) continue;
        update_subtree(neighbor, node, +1);
    }

    // Step 5: Answer for this node = most frequent color
    // We need to find which color achieves max_freq_global
    // Simple approach: track max_freq + scan (or maintain with multiset)
    sack_answer[node] = max_freq_global;  // store max frequency value
    // (to get actual color, maintain a separate set sorted by frequency)

    // Step 6: If keep=false, erase everything we added
    if (!keep) {
        // Erase current node
        global_freq[color[node]]--;

        // Erase light children
        for (int neighbor : adj[node]) {
            if (neighbor == par || neighbor == heavy_child_sack[node]) continue;
            update_subtree(neighbor, node, -1);
        }

        // Erase heavy child
        if (heavy_child_sack[node] != -1)
            update_subtree(heavy_child_sack[node], node, -1);

        // Reset max_freq (recompute lazily or maintain separately)
        max_freq_global = 0;
        for (int c = 1; c < MAXN; c++)
            if (global_freq[c] > 0)
                max_freq_global = max(max_freq_global, global_freq[c]);
    }
}

// ─────────────────────────────────────────────
// TECHNIQUE 2B: DSU ON TREES — CLEANER VERSION
// Uses Euler Tour + offline range processing
// Most competitive programmers use this version
// ─────────────────────────────────────────────
int in_time[MAXN], out_time[MAXN], euler_order[MAXN];
int timer_euler = 0;

// DFS with heavy child first for Euler tour
void dfs_euler_sack(int node, int par) {
    in_time[node]              = timer_euler;
    euler_order[timer_euler++] = node;

    // Heavy child first
    if (heavy_child_sack[node] != -1)
        dfs_euler_sack(heavy_child_sack[node], node);

    // Then light children
    for (int neighbor : adj[node]) {
        if (neighbor == par || neighbor == heavy_child_sack[node]) continue;
        dfs_euler_sack(neighbor, node);
    }

    out_time[node] = timer_euler - 1;
}

// Now: in Euler order, heavy chain is contiguous from in_time[v]
// Subtree of v = [in_time[v], out_time[v]]
// Heavy child subtree = [in_time[v]+1, out_time[heavy_child[v]]]
// Light children come after heavy child in Euler order

// DSU on Trees using Euler order (cleaner, same complexity)
int freq_euler[MAXN];             // frequency map indexed by color
int max_freq_euler = 0;
int ans_euler[MAXN];              // answer: max freq in subtree

void dfs_sack_clean(int node, int par, bool keep) {
    // Process light children (discard after)
    for (int neighbor : adj[node]) {
        if (neighbor == par || neighbor == heavy_child_sack[node]) continue;
        dfs_sack_clean(neighbor, node, false);
    }

    // Process heavy child (keep contribution)
    if (heavy_child_sack[node] != -1)
        dfs_sack_clean(heavy_child_sack[node], node, true);

    // Add current node
    freq_euler[color[node]]++;
    max_freq_euler = max(max_freq_euler, freq_euler[color[node]]);

    // Add all light children subtrees
    for (int neighbor : adj[node]) {
        if (neighbor == par || neighbor == heavy_child_sack[node]) continue;
        // Add range [in_time[neighbor], out_time[neighbor]] in Euler order
        for (int pos = in_time[neighbor]; pos <= out_time[neighbor]; pos++) {
            freq_euler[color[euler_order[pos]]]++;
            max_freq_euler = max(max_freq_euler,

freq_euler[color[euler_order[pos]]]);
        }
    }

    // Record answer for this node
    ans_euler[node] = max_freq_euler;

    // Clean up if not keeping
    if (!keep) {
        // Remove current node
        freq_euler[color[node]]--;

        // Remove light children
        for (int neighbor : adj[node]) {
            if (neighbor == par || neighbor == heavy_child_sack[node]) continue;
            for (int pos = in_time[neighbor]; pos <= out_time[neighbor]; pos++)
                freq_euler[color[euler_order[pos]]]--;
        }

        // Remove heavy child subtree
        if (heavy_child_sack[node] != -1) {
            for (int pos = in_time[heavy_child_sack[node]];
                      pos <= out_time[heavy_child_sack[node]];
pos++)
                freq_euler[color[euler_order[pos]]]--;
        }

        max_freq_euler = 0;
        // Note: recomputing max_freq after removal is O(N) in worst case
        // In practice, maintain a sorted multiset of frequencies for O(log N)
    }
}

// ─────────────────────────────────────────────
// DRIVER
// ─────────────────────────────────────────────
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Build tree (0-indexed):
    //        0(col=1)
    //       / \
    //      1(2) 2(1)
    //     / \     \
    //   3(2)  4(3)  5(1)
    //   /
    //  6(2)
    int n = 7;
    color[0]=1; color[1]=2; color[2]=1;
    color[3]=2; color[4]=3; color[5]=1; color[6]=2;

    auto add_edge = [&](int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    };
    add_edge(0,1); add_edge(0,2);
    add_edge(1,3); add_edge(1,4);
    add_edge(2,5);
    add_edge(3,6);

    // ── Test 1: Small-to-Large Distinct Colors ──
    for (int i = 0; i < n; i++)
        color_set[i] = nullptr;
    dfs_small_large(0, -1);

    cout << "=== Small-to-Large: Distinct Colors in Subtree ===\n";
    cout << "Node | Distinct Colors\n";
    for (int i = 0; i < n; i++)
        cout << "  " << i << "  |  " << distinct_count[i] << "\n";
    // Expected: 0→3, 1→2, 2→1, 3→1, 4→1, 5→1, 6→1

    // ── Test 2: Small-to-Large Most Frequent Color ──
    for (int i = 0; i < n; i++)
        freq_map[i] = nullptr;
    dfs_freq_merge(0, -1);

    cout << "\n=== Small-to-Large: Most Frequent Color in Subtree ===\n";
    cout << "Node | Most Frequent Color\n";
    for (int i = 0; i < n; i++)
        cout << "  " << i << "  |  " << most_freq_color[i] << "\n";
    // Expected: 0→1or2(tie), 1→2, 2→1, 3→2, 4→3, 5→1, 6→2

    // ── Test 3: DSU on Trees (Sack) ──
    dfs1_sack(0, -1);

    fill(global_freq,    global_freq    + MAXN, 0);
    fill(sack_answer,    sack_answer    + n, 0);
    max_freq_global = 0;
    dfs_sack(0, -1, true);

    cout << "\n=== DSU on Trees: Max Frequency in Subtree ===\n";
    cout << "Node | Max Frequency\n";
    for (int i = 0; i < n; i++)
        cout << "  " << i << "  |  " << sack_answer[i] << "\n";
    // Expected max frequencies: 0→3, 1→3, 2→2, 3→2, 4→1, 5→1, 6→1

    // ── Test 4: Euler Tour for DSU on Trees ──
    dfs_euler_sack(0, -1);

    cout << "\n=== Euler Order (Heavy Child First) ===\n";
    cout << "Pos:  ";
    for (int i = 0; i < n; i++) cout << i << " ";
    cout << "\nNode: ";
    for (int i = 0; i < n; i++) cout << euler_order[i] << " ";
    cout << "\n";

    cout << "\nNode | in_time | out_time\n";
    for (int i = 0; i < n; i++)
        cout << "  " << i << "  |    " << in_time[i]
             << "    |    " << out_time[i] << "\n";

    return 0;
}

/* ─────────────────────────────────────────────────────────────────
TIME COMPLEXITY:

  Small-to-Large Set Merging:
    Each element moves from smaller set to larger set.
    Set size at least doubles after each move.
    Each element moves at most O(log N) times.
    Each move costs O(log N) for set::insert.
    Total: O(N log²N)

    With unordered_set/unordered_map: O(N log N) average

  Small-to-Large with swap trick (pointer swap):
    Swap is O(1) → avoids reinserting larger set's elements
    Only smaller set's elements are reinserted: O(N log N) total insertions
    Each insertion O(log N) for ordered map → O(N log²N) worst case
    Each insertion O(1) for hash map → O(N log N) average

  DSU on Trees (Sack Algorithm):
    Each node's color is added/removed O(log N) times
      (it's a light child at most O(log N) levels up the tree)
    Each add/remove is O(1) with array-based frequency map
    Total: O(N log N)

    Note: Recomputing max_freq after removal can be O(N) naively.
    To fix: maintain a multiset<int> of frequencies → O(log N) per update.
    Or: use the "store answer during add phase only" trick.

SPACE COMPLEXITY:

  Small-to-Large:
    O(N) total elements across all sets at any time
    O(H) recursion stack

  DSU on Trees:
    O(N) global_freq array (indexed by color value)
    O(N) euler_order, in/out time arrays
    O(H) recursion stack
    Heavy child first DFS → stack depth = O(H) = O(N) worst case
    ─────────────────────────────────────────────────────────────────
*/
