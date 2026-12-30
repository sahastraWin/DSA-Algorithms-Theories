/*
===========================================================
PROBLEM:
Model equations/ratios as weighted graphs and answer queries.

Classic Problem — Evaluate Division (LeetCode 399):
  Given equations like a/b = k, find the value of x/y for queries.
  If path a→b exists (direct or indirect), the value is
  the product of edge weights along the path.

Example:
  equations: a/b=2.0, b/c=3.0
  queries: a/c=?, b/a=?, a/e=?
  a/c = (a/b)*(b/c) = 6.0
  b/a = 1/2.0 = 0.5
  a/e = -1 (unknown)

Also covers:
  - System of difference constraints (Bellman-Ford)
  - Ratio propagation with DFS/BFS
  - Union-Find with weighted edges

===========================================================
INTUITION (How to think):

EQUATION AS GRAPH:
- Each variable = a node.
- a/b = k → edge a→b with weight k, edge b→a with weight 1/k.
- Query x/y = product of weights on path from x to y.
- Use BFS/DFS to find the path and multiply weights.
- If no path exists → return -1.

UNION-FIND WITH WEIGHT (weighted DSU):
- Maintain weight[i] = ratio of i relative to its parent.
- find(x) returns (root, product_of_weights_to_root).
- unite(u, v, w): merge and set weights accordingly.
- Query(u, v): find both roots; if same root, compute ratio
  as weight[u]/weight[v] (relative to common root).

WHY GRAPH WORKS:
- a/b = k means "going from a to b multiplies by k".
- b/a = 1/k means "going back divides by k".
- Chaining: a→b→c means a/c = (a/b)*(b/c) = k1*k2.

===========================================================
TIME  COMPLEXITY:
  BFS per query: O(V + E) per query, O(Q*(V+E)) total
  Precompute all-pairs: O(V*(V+E)) using V BFS calls
  Weighted DSU: O(Q * α(V)) after O(E) build
SPACE COMPLEXITY: O(V + E)
===========================================================
*/

#include <bits/stdc++.h>
using namespace std;

// ========== 1. EVALUATE DIVISION — BFS APPROACH ==========
class EvaluateDivision {
    unordered_map<string, vector<pair<string,double>>> adj;

public:
    void buildGraph(vector<pair<string,string>>& equations, vector<double>& values) {
        for (int i = 0; i < (int)equations.size(); i++) {
            string u = equations[i].first, v = equations[i].second;
            double w = values[i];
            adj[u].push_back({v, w});
            adj[v].push_back({u, 1.0/w});
        }
    }

    // BFS to find product of weights on path from src to dst
    double bfsQuery(string src, string dst) {
        if (!adj.count(src) || !adj.count(dst)) return -1.0;
        if (src == dst) return 1.0;

        unordered_map<string, double> dist;
        queue<string> q;
        dist[src] = 1.0;
        q.push(src);

        while (!q.empty()) {
            string cur = q.front(); q.pop();
            for (auto& [nb, w] : adj[cur]) {
                if (!dist.count(nb)) {
                    dist[nb] = dist[cur] * w;
                    if (nb == dst) return dist[nb];
                    q.push(nb);
                }
            }
        }
        return dist.count(dst) ? dist[dst] : -1.0;
    }

    vector<double> calcEquation(vector<pair<string,string>>& equations,
                                 vector<double>& values,
                                 vector<pair<string,string>>& queries) {
        buildGraph(equations, values);
        vector<double> result;
        for (auto& [u, v] : queries)
            result.push_back(bfsQuery(u, v));
        return result;
    }
};

// ========== 2. EVALUATE DIVISION — WEIGHTED DSU ==========
class WeightedDSU {
    unordered_map<string, string> parent;
    unordered_map<string, double> weight; // weight[x] = x / parent[x]

    pair<string, double> find(const string& x) {
        if (parent[x] == x) return {x, 1.0};
        auto [root, w] = find(parent[x]);
        parent[x] = root;
        weight[x] *= w;
        return {root, weight[x]};
    }

public:
    void init(const string& x) {
        if (!parent.count(x)) { parent[x] = x; weight[x] = 1.0; }
    }

    void unite(const string& u, const string& v, double w) {
        // u / v = w  →  we want to store u relative to root
        init(u); init(v);
        auto [ru, wu] = find(u); // u = wu * ru
        auto [rv, wv] = find(v); // v = wv * rv
        if (ru == rv) return;
        // u/v = w, so (wu*ru)/(wv*rv) = w, so ru/rv = w * wv/wu
        parent[ru] = rv;
        weight[ru] = w * wv / wu;
    }

    double query(const string& u, const string& v) {
        if (!parent.count(u) || !parent.count(v)) return -1.0;
        auto [ru, wu] = find(u);
        auto [rv, wv] = find(v);
        if (ru != rv) return -1.0;
        return wu / wv; // u/v = (wu * root) / (wv * root) = wu/wv
    }
};

// ========== 3. SYSTEM OF DIFFERENCE CONSTRAINTS ==========
// Given constraints: x_j - x_i <= w_{ij}
// Add edge i→j with weight w. Run Bellman-Ford from super source.
// Feasible iff no negative cycle.
// Shortest path dist[j] - dist[i] = tightest constraint.
bool solveDifferenceConstraints(int n, vector<tuple<int,int,int>>& constraints) {
    // Add super source (node n) with edge to every node with weight 0
    vector<vector<pair<int,int>>> adj(n+1);
    for (int i = 0; i < n; i++) adj[n].push_back({i, 0});
    for (auto& [i, j, w] : constraints) adj[i].push_back({j, w});

    // Bellman-Ford from super source
    vector<int> dist(n+1, 0);
    for (int iter = 0; iter < n; iter++) {
        for (int u = 0; u <= n; u++)
            for (auto& [v, w] : adj[u])
                dist[v] = min(dist[v], dist[u] + w);
    }

    // Check negative cycle
    for (int u = 0; u <= n; u++)
        for (auto& [v, w] : adj[u])
            if (dist[u] + w < dist[v]) return false; // infeasible

    return true;
}

// ========== 4. CURRENCY EXCHANGE — DETECT ARBITRAGE ==========
// Rates[i][j] = exchange rate from currency i to j
// Arbitrage exists if there's a cycle with product > 1
// Equivalent: take log of rates, find positive cycle
// Use Bellman-Ford on negated log weights
bool hasArbitrage(int n, vector<vector<double>>& rates) {
    // Use negative log: product > 1 ↔ sum of (-log) < 0
    vector<double> dist(n, 0.0); // start with all 0

    for (int iter = 0; iter < n - 1; iter++) {
        for (int u = 0; u < n; u++)
            for (int v = 0; v < n; v++)
                if (rates[u][v] > 0)
                    dist[v] = min(dist[v], dist[u] - log(rates[u][v]));
    }

    // Check for negative cycle (arbitrage)
    for (int u = 0; u < n; u++)
        for (int v = 0; v < n; v++)
            if (rates[u][v] > 0 && dist[u] - log(rates[u][v]) < dist[v])
                return true;

    return false;
}

int main() {
    // Evaluate Division (BFS)
    {
        EvaluateDivision ed;
        vector<pair<string,string>> eq = {{"a","b"},{"b","c"}};
        vector<double> vals = {2.0, 3.0};
        vector<pair<string,string>> queries = {{"a","c"},{"b","a"},{"a","e"}};
        auto res = ed.calcEquation(eq, vals, queries);
        cout << "Evaluate Division (BFS): ";
        for (double r : res) cout << r << " ";
        cout << "\n";
    }

    // Evaluate Division (Weighted DSU)
    {
        WeightedDSU dsu;
        dsu.unite("a","b",2.0);
        dsu.unite("b","c",3.0);
        cout << "a/c = " << dsu.query("a","c") << "\n"; // 6.0
        cout << "b/a = " << dsu.query("b","a") << "\n"; // 0.5
        cout << "a/e = " << dsu.query("a","e") << "\n"; // -1
    }

    // Currency arbitrage
    {
        // USD→EUR→GBP→USD with rates that create arbitrage
        vector<vector<double>> rates = {
            {1.0, 0.741, 0.657},   // USD→
            {1.349, 1.0, 0.888},   // EUR→
            {1.521, 1.126, 1.0}    // GBP→
        };
        cout << "Arbitrage exists: " << (hasArbitrage(3, rates) ? "YES" : "NO") << "\n";
    }

    return 0;
}
