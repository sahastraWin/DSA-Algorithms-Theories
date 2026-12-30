/*
 * Greedy on Graphs - Key Algorithms
 * Theory code from the "Greedy" notes, with a small tested example.
 */
#include <bits/stdc++.h>
using namespace std;

int primMST(vector<vector<pair<int,int>>>& adj, int n) {
    vector<int> minCost(n, INT_MAX);
    vector<bool> inMST(n, false);
    priority_queue<pair<int,int>,
                   vector<pair<int,int>>,
                   greater<>> pq;

    minCost[0] = 0;
    pq.push({0, 0});   // {cost, node}
    int totalCost = 0;

    while (!pq.empty()) {
        auto [cost, node] = pq.top(); pq.pop();

        if (inMST[node]) continue;
        inMST[node] = true;
        totalCost += cost;

        for (auto [neighbor, weight] : adj[node]) {
            if (!inMST[neighbor] && weight < minCost[neighbor]) {
                minCost[neighbor] = weight;
                pq.push({weight, neighbor});
            }
        }
    }

    return totalCost;
}

int kruskalMST(vector<tuple<int,int,int>>& edges, int n) {
    // edges = {weight, u, v}
    sort(edges.begin(), edges.end());  // sort by weight — greedy!

    vector<int> parent(n);
    iota(parent.begin(), parent.end(), 0);

    function<int(int)> find = [&](int x) {
        return parent[x] == x ? x : parent[x] = find(parent[x]);
    };

    int totalCost = 0, edgesAdded = 0;

    for (auto& [w, u, v] : edges) {
        int pu = find(u), pv = find(v);
        if (pu != pv) {
            parent[pu] = pv;
            totalCost += w;
            edgesAdded++;
            if (edgesAdded == n - 1) break;
        }
    }

    return totalCost;
}

vector<int> dijkstra(vector<vector<pair<int,int>>>& adj, int src, int n) {
    vector<int> dist(n, INT_MAX);
    priority_queue<pair<int,int>,
                   vector<pair<int,int>>,
                   greater<>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;   // stale entry

        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }

    return dist;
}

int main() {
    vector<vector<pair<int,int>>> adj(4);
    auto add = [&](int u, int v, int w) { adj[u].push_back({v, w}); adj[v].push_back({u, w}); };
    add(0, 1, 1); add(1, 2, 2); add(0, 2, 4); add(2, 3, 3);
    assert(primMST(adj, 4) == 6);
    assert((dijkstra(adj, 0, 4) == vector<int>{0, 1, 3, 6}));
    vector<tuple<int,int,int>> e = {{1, 0, 1}, {2, 1, 2}, {4, 0, 2}, {3, 2, 3}};   // {weight, u, v}
    assert(kruskalMST(e, 4) == 6);
    cout << "Greedy on Graphs: all checks passed\n";
    return 0;
}
