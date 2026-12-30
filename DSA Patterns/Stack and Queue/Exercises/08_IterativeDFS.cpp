/*
=============================================================================
QUESTION:
    Implement Iterative DFS (Depth-First Search) using an explicit stack
    for graphs and binary trees. Solve:
    1. Iterative DFS on a graph (connected components, path finding)
    2. Iterative pre-order, in-order, post-order traversal of a binary tree
    3. Iterative flood fill
    Without using system recursion stack.

INTUITION:
    WHY ITERATIVE DFS?
      Recursive DFS uses the system call stack, which is limited (~1MB).
      For large graphs/trees with depth n, recursion causes stack overflow.
      Explicit stack on heap has no such limit.

    RECURSIVE DFS vs ITERATIVE DFS:
      Recursive: OS manages the call stack implicitly.
      Iterative: We manage a stack<int> explicitly.

    GRAPH DFS (iterative):
      Push start node. While stack not empty:
        Pop node u. If visited: skip. Mark visited. Process u.
        Push ALL neighbors of u (unvisited ones).
      NOTE: recursive DFS visits neighbors in one order; iterative in reverse
      (because stack reverses the order). Push in reverse to match.

    BINARY TREE PRE-ORDER (Root → Left → Right):
      Push root. While stack not empty:
        Pop node. Visit node. Push RIGHT child then LEFT child.
        (RIGHT first so LEFT comes out first — LIFO reversal)

    BINARY TREE IN-ORDER (Left → Root → Right):
      Use a "cur" pointer.
      While cur != null OR stack not empty:
        Go left as far as possible, pushing nodes.
        Pop, visit, go right.

    BINARY TREE POST-ORDER (Left → Right → Root):
      Method: two stacks, or reverse a modified pre-order.
      Modified pre-order (Root → Right → Left), then reverse → post-order.

TC: O(V + E) for graph DFS | O(n) for tree traversal
SC: O(V) for graph | O(h) for tree (h = height)
=============================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// ─── Graph DFS ───────────────────────────────────────────────────
// Returns nodes in DFS visit order starting from src
vector<int> graphDFS(vector<vector<int>>& adj, int src, int n) {
    vector<bool> visited(n, false);
    stack<int> st;
    vector<int> order;

    st.push(src);
    while (!st.empty()) {
        int u = st.top(); st.pop();
        if (visited[u]) continue;
        visited[u] = true;
        order.push_back(u);
        // Push neighbors in reverse order to match recursive DFS order
        for (int i = (int)adj[u].size() - 1; i >= 0; i--)
            if (!adj[u][i] || !visited[adj[u][i]])
                st.push(adj[u][i]);
    }
    return order;
}

// Count connected components using iterative DFS
int countComponents(int n, vector<vector<int>>& adj) {
    vector<bool> visited(n, false);
    int count = 0;

    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            count++;
            stack<int> st;
            st.push(i);
            while (!st.empty()) {
                int u = st.top(); st.pop();
                if (visited[u]) continue;
                visited[u] = true;
                for (int v : adj[u])
                    if (!visited[v]) st.push(v);
            }
        }
    }
    return count;
}

// ─── Binary Tree Traversals ───────────────────────────────────────
struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
};

// Pre-order: Root → Left → Right
vector<int> preOrder(TreeNode* root) {
    vector<int> res;
    if (!root) return res;
    stack<TreeNode*> st;
    st.push(root);
    while (!st.empty()) {
        TreeNode* node = st.top(); st.pop();
        res.push_back(node->val);
        if (node->right) st.push(node->right);   // right first (LIFO)
        if (node->left)  st.push(node->left);
    }
    return res;
}

// In-order: Left → Root → Right
vector<int> inOrder(TreeNode* root) {
    vector<int> res;
    stack<TreeNode*> st;
    TreeNode* cur = root;
    while (cur || !st.empty()) {
        while (cur) { st.push(cur); cur = cur->left; }   // go left
        cur = st.top(); st.pop();
        res.push_back(cur->val);   // visit root
        cur = cur->right;           // go right
    }
    return res;
}

// Post-order: Left → Right → Root
vector<int> postOrder(TreeNode* root) {
    vector<int> res;
    if (!root) return res;
    stack<TreeNode*> st;
    st.push(root);
    while (!st.empty()) {
        TreeNode* node = st.top(); st.pop();
        res.push_back(node->val);
        if (node->left)  st.push(node->left);
        if (node->right) st.push(node->right);
    }
    reverse(res.begin(), res.end());   // reverse Root→Right→Left to get Left→Right→Root
    return res;
}

// Flood Fill (iterative DFS)
vector<vector<int>> floodFill(vector<vector<int>>& image, int sr, int sc, int color) {
    int R = image.size(), C = image[0].size();
    int origColor = image[sr][sc];
    if (origColor == color) return image;

    stack<pair<int,int>> st;
    st.push({sr, sc});
    image[sr][sc] = color;

    int dr[] = {0, 0, 1, -1};
    int dc[] = {1, -1, 0, 0};

    while (!st.empty()) {
        auto [r, c] = st.top(); st.pop();
        for (int i = 0; i < 4; i++) {
            int nr = r + dr[i], nc = c + dc[i];
            if (nr >= 0 && nr < R && nc >= 0 && nc < C && image[nr][nc] == origColor) {
                image[nr][nc] = color;
                st.push({nr, nc});
            }
        }
    }
    return image;
}

void printVec(const string& name, vector<int>& v) {
    cout << "  " << name << ": ";
    for (int x : v) cout << x << " ";
    cout << "\n";
}

int main() {
    cout << "=== Graph Iterative DFS ===\n";
    int n = 6;
    vector<vector<int>> adj(n);
    auto addEdge = [&](int u, int v){ adj[u].push_back(v); adj[v].push_back(u); };
    addEdge(0,1); addEdge(0,2); addEdge(1,3); addEdge(2,4); addEdge(4,5);

    auto order = graphDFS(adj, 0, n);
    cout << "  DFS from 0: ";
    for (int x : order) cout << x << " ";
    cout << "\n";

    vector<vector<int>> adj2(7);
    auto addEdge2 = [&](int u, int v){ adj2[u].push_back(v); adj2[v].push_back(u); };
    addEdge2(0,1); addEdge2(1,2); addEdge2(3,4); addEdge2(5,6);
    cout << "  Connected components: " << countComponents(7, adj2) << "\n"; // 3

    cout << "\n=== Binary Tree Traversals ===\n";
    //        1
    //       / \
    //      2   3
    //     / \   \
    //    4   5   6
    TreeNode* root = new TreeNode(1);
    root->left  = new TreeNode(2); root->right = new TreeNode(3);
    root->left->left  = new TreeNode(4);
    root->left->right = new TreeNode(5);
    root->right->right = new TreeNode(6);

    auto pre  = preOrder(root);   printVec("Pre-order ", pre);   // 1 2 4 5 3 6
    auto in   = inOrder(root);    printVec("In-order  ", in);    // 4 2 5 1 3 6
    auto post = postOrder(root);  printVec("Post-order", post);  // 4 5 2 6 3 1

    cout << "\n=== Flood Fill ===\n";
    vector<vector<int>> image = {{1,1,1},{1,1,0},{1,0,1}};
    floodFill(image, 1, 1, 2);
    cout << "  After flood fill (sr=1,sc=1,color=2):\n";
    for (auto& row : image) {
        cout << "  ";
        for (int x : row) cout << x << " ";
        cout << "\n";
    }

    return 0;
}
