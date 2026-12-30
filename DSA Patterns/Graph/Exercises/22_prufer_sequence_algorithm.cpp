/*
=============================================================================
  PRÜFER SEQUENCE ALGORITHM
=============================================================================
  Category      : Specialized Problems
  Function      : Bijective mapping between labeled trees and sequences.
  Algorithm Type: Graph Theory (Combinatorial)

  INTUITION:
  Every labeled tree on n nodes (labeled 0..n-1) has a unique PRÜFER SEQUENCE
  of length n-2. This gives a bijection: labeled trees ↔ sequences in [0,n-1]^(n-2).

  ENCODE (Tree → Prüfer Sequence):
    Repeat n-2 times:
      1. Find the smallest leaf (degree 1 node).
      2. Append its NEIGHBOR to the sequence.
      3. Remove the leaf from the tree.
    (The last two remaining nodes are always the two endpoints of the last edge.)

  DECODE (Prüfer Sequence → Tree):
    1. Count degrees: each node's degree = 1 + (# times it appears in sequence).
    2. Repeat for each value p in sequence:
       Find smallest node with degree 1 (not in sequence).
       Add edge (node, p). Decrement both degrees.
    3. Connect the final two nodes with degree 1.

  CAYLEY'S FORMULA: Number of labeled trees on n nodes = n^(n-2).
  (Each sequence in [0,n-1]^(n-2) is valid → n^(n-2) trees.)

  APPLICATIONS:
    - Counting labeled trees.
    - Generating random spanning trees.
    - Encoding network topology compactly.

  0-BASED node indexing (sequence values in range [0, n-1]).
  TC: O(n log n) for encode/decode
  SC: O(n)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// Encode labeled tree (given as adjacency list) to Prüfer sequence
vector<int> pruferEncode(int n, vector<pair<int,int>>& edges) {
    vector<int> degree(n, 0);
    vector<set<int>> adj(n);
    for (auto& [u,v] : edges) {
        adj[u].insert(v); adj[v].insert(u);
        degree[u]++; degree[v]++;
    }

    // Min-heap to always find smallest leaf
    priority_queue<int, vector<int>, greater<int>> leaves;
    for (int i = 0; i < n; i++) if (degree[i] == 1) leaves.push(i);

    vector<int> seq;
    int removed = 0;
    while (removed < n - 2) {
        int leaf = leaves.top(); leaves.pop();
        int neighbor = *adj[leaf].begin();
        seq.push_back(neighbor);
        adj[leaf].erase(neighbor);
        adj[neighbor].erase(leaf);
        degree[leaf]--;
        degree[neighbor]--;
        if (degree[neighbor] == 1) leaves.push(neighbor);
        removed++;
    }
    return seq;
}

// Decode Prüfer sequence to tree (list of edges)
vector<pair<int,int>> pruferDecode(int n, vector<int>& seq) {
    vector<int> degree(n, 1); // each node starts with degree 1
    for (int x : seq) degree[x]++;

    // Min-heap of leaves (degree == 1)
    priority_queue<int, vector<int>, greater<int>> leaves;
    for (int i = 0; i < n; i++) if (degree[i] == 1) leaves.push(i);

    vector<pair<int,int>> edges;
    for (int p : seq) {
        int leaf = leaves.top(); leaves.pop();
        edges.push_back({leaf, p});
        degree[leaf]--;
        degree[p]--;
        if (degree[p] == 1) leaves.push(p);
    }

    // Connect the last two remaining nodes
    vector<int> remaining;
    for (int i = 0; i < n; i++) if (degree[i] == 1) remaining.push_back(i);
    edges.push_back({remaining[0], remaining[1]});

    return edges;
}

// Count labeled spanning trees = n^(n-2) (Cayley's formula)
long long cayleyCount(int n) {
    long long result = 1;
    for (int i = 0; i < n-2; i++) result *= n;
    return result;
}

// Generate ALL labeled trees on n nodes via all Prüfer sequences
vector<vector<pair<int,int>>> allLabeledTrees(int n) {
    vector<vector<pair<int,int>>> trees;
    if (n == 2) { trees.push_back({{0,1}}); return trees; }

    vector<int> seq(n-2, 0);
    while (true) {
        auto edges = pruferDecode(n, seq);
        trees.push_back(edges);
        // Increment sequence
        int carry = 1;
        for (int i = n-3; i >= 0 && carry; i--) {
            seq[i] += carry;
            if (seq[i] >= n) { seq[i] = 0; carry = 1; }
            else carry = 0;
        }
        if (carry) break;
    }
    return trees;
}

// Verify encode-decode round-trip
bool verify(int n, vector<pair<int,int>>& edges) {
    auto seq = pruferEncode(n, edges);
    auto decoded = pruferDecode(n, seq);
    // Compare edge sets (normalize by sorting)
    auto normalize = [](vector<pair<int,int>> e) {
        for (auto& p : e) if (p.first > p.second) swap(p.first, p.second);
        sort(e.begin(), e.end());
        return e;
    };
    return normalize(edges) == normalize(decoded);
}

int main() {
    cout << "===== Prüfer Sequence (0-based) =====\n";

    cout << "\n--- Encode: Tree → Sequence ---\n";
    // Tree: 0-1-2-3-4 (path), edges: 0-1, 1-2, 2-3, 3-4
    int n1 = 5;
    vector<pair<int,int>> path = {{0,1},{1,2},{2,3},{3,4}};
    auto seq1 = pruferEncode(n1, path);
    cout << "Path 0-1-2-3-4: Prüfer = ";
    for (int x : seq1) cout << x << " "; cout << "(expect 1 2 3)\n";

    // Star: center=0, leaves 1,2,3,4
    vector<pair<int,int>> star = {{0,1},{0,2},{0,3},{0,4}};
    auto seq2 = pruferEncode(n1, star);
    cout << "Star (center=0): Prüfer = ";
    for (int x : seq2) cout << x << " "; cout << "(expect 0 0 0)\n";

    // General tree
    int n2 = 7;
    vector<pair<int,int>> tree = {{0,1},{0,2},{2,3},{2,4},{4,5},{4,6}};
    auto seq3 = pruferEncode(n2, tree);
    cout << "General tree (7 nodes): Prüfer = ";
    for (int x : seq3) cout << x << " "; cout << "\n";

    cout << "\n--- Decode: Sequence → Tree ---\n";
    vector<int> seq4 = {3, 3, 3, 4}; // n=6
    auto edges4 = pruferDecode(6, seq4);
    cout << "Prüfer [3 3 3 4] (n=6) → edges: ";
    for (auto& [u,v] : edges4) cout << u << "-" << v << " "; cout << "\n";

    cout << "\n--- Round-Trip Verification ---\n";
    cout << "Path:         " << (verify(n1, path) ? "PASS ✓" : "FAIL ✗") << "\n";
    cout << "Star:         " << (verify(n1, star) ? "PASS ✓" : "FAIL ✗") << "\n";
    cout << "General tree: " << (verify(n2, tree) ? "PASS ✓" : "FAIL ✗") << "\n";

    cout << "\n===== Cayley's Formula: n^(n-2) labeled trees =====\n";
    for (int n = 2; n <= 8; n++)
        cout << "  n=" << n << " → " << cayleyCount(n) << " labeled trees\n";

    cout << "\n===== All Labeled Trees on n=4 =====\n";
    auto allTrees = allLabeledTrees(4);
    cout << "Total: " << allTrees.size() << " trees (Cayley: " << cayleyCount(4) << ")\n";
    for (int i = 0; i < (int)allTrees.size(); i++) {
        cout << "  Tree " << i << ": ";
        for (auto& [u,v] : allTrees[i]) cout << u << "-" << v << " ";
        cout << "\n";
    }

    cout << "\n===== Node Degree from Prüfer Sequence =====\n";
    cout << "Property: degree(v) in tree = 1 + (# occurrences of v in Prüfer seq)\n";
    vector<int> demo = {1, 1, 2, 0}; // n=6
    vector<int> degr(6, 1);
    for (int x : demo) degr[x]++;
    cout << "Seq [1 1 2 0] (n=6): degrees = ";
    for (int i=0;i<6;i++) cout << "d["<<i<<"]="<<degr[i]<<" "; cout << "\n";

    return 0;
}
