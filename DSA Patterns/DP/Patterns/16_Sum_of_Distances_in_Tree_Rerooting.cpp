#include <bits/stdc++.h>
using namespace std;

int n;
vector<vector<int>> adj;
vector<long long> subtreeSize; // size of subtree rooted at v
vector<long long> downDist;    // sum of distances to nodes inside v's subtree
vector<long long> ans;         // final answer with each node as the root

void dfs1(int v, int parent) {
    subtreeSize[v] = 1;
    downDist[v] = 0;

    for (int child : adj[v]) {
        if (child == parent) continue;
        dfs1(child, v);
        subtreeSize[v] += subtreeSize[child];
        // every node in the child's subtree is 1 step farther via this edge
        downDist[v] += downDist[child] + subtreeSize[child];
    }
}

void dfs2(int v, int parent) {
    for (int child : adj[v]) {
        if (child == parent) continue;

        // Moving the root from v to child:
        //  - nodes inside child's subtree get 1 closer   (-subtreeSize[child])
        //  - all other nodes get 1 farther               (+(n - subtreeSize[child]))
        ans[child] = ans[v] - subtreeSize[child] + (n - subtreeSize[child]);
        dfs2(child, v);
    }
}

vector<long long> sumOfDistancesInTree(int numNodes, vector<vector<int>>& edges) {
    n = numNodes;
    adj.assign(n, {});
    subtreeSize.assign(n, 0);
    downDist.assign(n, 0);
    ans.assign(n, 0);

    for (auto& edge : edges) {
        adj[edge[0]].push_back(edge[1]);
        adj[edge[1]].push_back(edge[0]);
    }

    dfs1(0, -1);
    ans[0] = downDist[0];
    dfs2(0, -1);
    return ans;
}

int main() {
    vector<vector<int>> edges = {{0, 1}, {0, 2}, {2, 3}, {2, 4}, {2, 5}};
    vector<long long> result = sumOfDistancesInTree(6, edges);
    for (long long distance : result) cout << distance << " ";
    cout << "\n"; // 8 12 6 10 10 10
    return 0;
}

/*
🧠 INTUITION:
Shifting the root across one edge (v -> child) changes every distance by exactly
1. The child's subtree gets closer, and everyone else gets farther. So the new
answer is derived from the old one in O(1).

⏱️ TC / SC:
Time O(n), Space O(n)
*/
