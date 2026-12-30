/*
=============================================================================
QUESTION:
    Implement BFS (Breadth-First Search) using a standard queue for:
    1. Level-order traversal of a binary tree
    2. Shortest path in an unweighted graph
    3. Rotting Oranges (multi-source BFS)
    4. Word Ladder (BFS on implicit graph)

INTUITION:
    BFS explores all nodes at distance d before exploring nodes at d+1.
    This guarantees finding the SHORTEST PATH in unweighted graphs.

    QUEUE ROLE:
      BFS uses a QUEUE (FIFO) because nodes at the same level are
      processed in the order they were discovered.
      STACK would give DFS, not BFS.

    LEVEL-ORDER TRAVERSAL:
      Push root. While queue not empty:
        Process all nodes at the CURRENT LEVEL (use queue.size() snapshot).
        For each: pop, record value, push children.
      This separates levels cleanly.

    SHORTEST PATH IN UNWEIGHTED GRAPH:
      dist[src] = 0. Push src. While queue not empty:
        Pop u. For each unvisited neighbor v:
          dist[v] = dist[u] + 1. Push v.
      The first time we reach a node = shortest distance.

    MULTI-SOURCE BFS (Rotting Oranges):
      Initialize queue with ALL starting sources simultaneously.
      BFS from all sources in parallel — each source "spreads" evenly.
      Useful when asking "minimum time for all nodes to be reached."

    WORD LADDER (BFS on implicit graph):
      Each word is a node. Edge exists if words differ by exactly 1 letter.
      Graph is never built; neighbors are generated on-the-fly.
      BFS gives shortest transformation sequence length.

TC: BFS → O(V + E) | Level order → O(n) | Rotting → O(R*C) | Word Ladder → O(L^2 * N)
SC: O(V) for queue
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// ─── Binary Tree BFS ─────────────────────────────────────────────
struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
};

// Level-order traversal (returns 2D vector: each inner vector = one level)
vector<vector<int>> levelOrder(TreeNode* root) {
    vector<vector<int>> result;
    if (!root) return result;
    queue<TreeNode*> q;
    q.push(root);

    while (!q.empty()) {
        int sz = q.size();
        vector<int> level;
        for (int i = 0; i < sz; i++) {
            TreeNode* node = q.front(); q.pop();
            level.push_back(node->val);
            if (node->left)  q.push(node->left);
            if (node->right) q.push(node->right);
        }
        result.push_back(level);
    }
    return result;
}

// Right side view of binary tree (last node at each level)
vector<int> rightSideView(TreeNode* root) {
    vector<int> result;
    if (!root) return result;
    queue<TreeNode*> q;
    q.push(root);

    while (!q.empty()) {
        int sz = q.size();
        for (int i = 0; i < sz; i++) {
            TreeNode* node = q.front(); q.pop();
            if (i == sz - 1) result.push_back(node->val);
            if (node->left)  q.push(node->left);
            if (node->right) q.push(node->right);
        }
    }
    return result;
}

// ─── Graph BFS ───────────────────────────────────────────────────
vector<int> shortestPath(int n, vector<vector<int>>& adj, int src) {
    vector<int> dist(n, -1);
    queue<int> q;
    dist[src] = 0;
    q.push(src);

    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    return dist;
}

// ─── Rotting Oranges (Multi-source BFS) ──────────────────────────
int rottingOranges(vector<vector<int>>& grid) {
    int R = grid.size(), C = grid[0].size();
    queue<pair<int,int>> q;
    int fresh = 0;

    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) {
            if (grid[i][j] == 2) q.push({i, j});   // all rotten at t=0
            if (grid[i][j] == 1) fresh++;
        }

    if (fresh == 0) return 0;

    int dr[] = {0, 0, 1, -1};
    int dc[] = {1, -1, 0, 0};
    int time = 0;

    while (!q.empty()) {
        int sz = q.size();
        bool rotted = false;
        for (int i = 0; i < sz; i++) {
            auto [r, c] = q.front(); q.pop();
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < R && nc >= 0 && nc < C && grid[nr][nc] == 1) {
                    grid[nr][nc] = 2;
                    fresh--;
                    q.push({nr, nc});
                    rotted = true;
                }
            }
        }
        if (rotted) time++;
    }
    return (fresh == 0) ? time : -1;
}

// ─── Word Ladder ─────────────────────────────────────────────────
int wordLadder(string beginWord, string endWord, vector<string>& wordList) {
    unordered_set<string> wordSet(wordList.begin(), wordList.end());
    if (!wordSet.count(endWord)) return 0;

    queue<pair<string,int>> q;
    q.push({beginWord, 1});
    unordered_set<string> visited;
    visited.insert(beginWord);

    while (!q.empty()) {
        auto [word, dist] = q.front(); q.pop();
        for (int i = 0; i < (int)word.size(); i++) {
            string next = word;
            for (char c = 'a'; c <= 'z'; c++) {
                next[i] = c;
                if (next == endWord) return dist + 1;
                if (wordSet.count(next) && !visited.count(next)) {
                    visited.insert(next);
                    q.push({next, dist + 1});
                }
            }
        }
    }
    return 0;
}

int main() {
    //        1
    //       / \
    //      2   3
    //     / \   \
    //    4   5   6
    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2); root->right = new TreeNode(3);
    root->left->left = new TreeNode(4); root->left->right = new TreeNode(5);
    root->right->right = new TreeNode(6);

    cout << "=== Level-Order Traversal ===\n";
    auto levels = levelOrder(root);
    for (int i = 0; i < (int)levels.size(); i++) {
        cout << "  Level " << i << ": ";
        for (int x : levels[i]) cout << x << " ";
        cout << "\n";
    }

    cout << "\n=== Right Side View ===\n";
    auto rsv = rightSideView(root);
    for (int x : rsv) cout << x << " "; cout << "\n"; // 1 3 6

    cout << "\n=== Shortest Path (Graph BFS) ===\n";
    int n = 6; vector<vector<int>> adj(n);
    auto addEdge = [&](int u, int v){ adj[u].push_back(v); adj[v].push_back(u); };
    addEdge(0,1); addEdge(0,2); addEdge(1,3); addEdge(2,4); addEdge(4,5);
    auto dist = shortestPath(n, adj, 0);
    for (int i = 0; i < n; i++) cout << "  dist[0][" << i << "] = " << dist[i] << "\n";

    cout << "\n=== Rotting Oranges ===\n";
    vector<vector<int>> grid = {{2,1,1},{1,1,0},{0,1,1}};
    cout << "  Min time: " << rottingOranges(grid) << "\n"; // 4

    cout << "\n=== Word Ladder ===\n";
    vector<string> words = {"hot","dot","dog","lot","log","cog"};
    cout << "  hit→cog: " << wordLadder("hit", "cog", words) << "\n"; // 5

    return 0;
}
