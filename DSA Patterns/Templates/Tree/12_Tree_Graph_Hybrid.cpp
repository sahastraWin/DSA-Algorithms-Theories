/*
 * TREE + GRAPH HYBRID PROBLEMS
 * ============================
 * Problems Covered:
 * 1. All Nodes Distance K from Target Node
 * 2. Time to Burn a Tree (fire spreads from a node)
 * 3. Clone a Binary Tree (deep copy)
 * 4. Flatten Binary Tree to Linked List
 * 5. Clone Graph (graph represented as adjacency list)
 * 6. Number of Connected Components in Tree after Edge Removal
 *
 * INTUITION:
 * ----------
 * All Nodes Distance K:
 *   The key challenge: in a tree, you can only go down naturally.
 *   To go "up" or to the other subtree, build a parent map first (BFS/DFS).
 *   Then do multi-directional BFS from the target node,
 *   treating each node's left, right, AND parent as neighbors.
 *
 * Time to Burn Tree:
 *   Same parent-map approach. BFS from the fire-start node.
 *   Each BFS level = 1 second. Answer = number of BFS levels - 1.
 *
 * Flatten to Linked List (Preorder):
 *   Key insight: after flattening, each node's right = next in preorder.
 *   Method: find the rightmost node of left subtree, attach right subtree there,
 *   move left subtree to right, set left = null. Repeat for each node.
 *   (Morris traversal style)
 *
 * Clone Binary Tree:
 *   Preorder: create new node for current, recursively clone left and right.
 *   Use a map to handle trees with random pointers.
 *
 * TC: O(N) for all problems
 * SC: O(N) for parent map, O(N) for BFS queue
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

// -------------------------------------------------------
// HELPER: Build parent map (node -> parent)
// -------------------------------------------------------
void buildParentMap(TreeNode* root,
                    unordered_map<TreeNode*, TreeNode*>& parentMap) {
    if (!root) return;
    if (root->left) {
        parentMap[root->left]  = root;
        buildParentMap(root->left, parentMap);
    }
    if (root->right) {
        parentMap[root->right] = root;
        buildParentMap(root->right, parentMap);
    }
}

// HELPER: Find target node by value
TreeNode* findNode(TreeNode* root, int val) {
    if (!root) return nullptr;
    if (root->val == val) return root;
    TreeNode* left = findNode(root->left, val);
    return left ? left : findNode(root->right, val);
}

// -------------------------------------------------------
// 1. ALL NODES DISTANCE K FROM TARGET
// -------------------------------------------------------
vector<int> distanceK(TreeNode* root, int targetVal, int k) {
    unordered_map<TreeNode*, TreeNode*> parentMap;
    buildParentMap(root, parentMap);

    TreeNode* target = findNode(root, targetVal);
    if (!target) return {};

    unordered_set<TreeNode*> visited;
    queue<TreeNode*> q;
    q.push(target);
    visited.insert(target);

    int dist = 0;
    while (!q.empty() && dist < k) {
        int sz = q.size();
        for (int i = 0; i < sz; i++) {
            TreeNode* node = q.front(); q.pop();
            // Expand to left, right, parent
            for (TreeNode* neighbor : {node->left, node->right, parentMap.count(node) ? parentMap[node] : nullptr}) {
                if (neighbor && !visited.count(neighbor)) {
                    visited.insert(neighbor);
                    q.push(neighbor);
                }
            }
        }
        dist++;
    }

    vector<int> res;
    while (!q.empty()) {
        res.push_back(q.front()->val);
        q.pop();
    }
    return res;
}

// -------------------------------------------------------
// 2. TIME TO BURN TREE (fire starts at a node)
// -------------------------------------------------------
int timeToBurn(TreeNode* root, int startVal) {
    unordered_map<TreeNode*, TreeNode*> parentMap;
    buildParentMap(root, parentMap);

    TreeNode* start = findNode(root, startVal);
    if (!start) return 0;

    unordered_set<TreeNode*> visited;
    queue<TreeNode*> q;
    q.push(start);
    visited.insert(start);

    int time = 0;
    while (!q.empty()) {
        int sz = q.size();
        bool spread = false;
        for (int i = 0; i < sz; i++) {
            TreeNode* node = q.front(); q.pop();
            for (TreeNode* neighbor : {node->left, node->right,
                                       parentMap.count(node) ? parentMap[node] : nullptr}) {
                if (neighbor && !visited.count(neighbor)) {
                    visited.insert(neighbor);
                    q.push(neighbor);
                    spread = true;
                }
            }
        }
        if (spread) time++;
    }
    return time;
}

// -------------------------------------------------------
// 3. CLONE BINARY TREE (deep copy)
// -------------------------------------------------------
TreeNode* cloneTree(TreeNode* root) {
    if (!root) return nullptr;
    TreeNode* newNode = new TreeNode(root->val);
    newNode->left  = cloneTree(root->left);
    newNode->right = cloneTree(root->right);
    return newNode;
}

// -------------------------------------------------------
// 4. FLATTEN BINARY TREE TO LINKED LIST (preorder)
// Each node: right = next preorder node, left = null
// -------------------------------------------------------
void flatten(TreeNode* root) {
    TreeNode* curr = root;
    while (curr) {
        if (curr->left) {
            // Find rightmost of left subtree
            TreeNode* rightmost = curr->left;
            while (rightmost->right) rightmost = rightmost->right;
            // Attach current right subtree to rightmost
            rightmost->right = curr->right;
            // Move left subtree to right
            curr->right = curr->left;
            curr->left  = nullptr;
        }
        curr = curr->right;
    }
}

// -------------------------------------------------------
// 5. CLONE GRAPH
// -------------------------------------------------------
struct GraphNode {
    int val;
    vector<GraphNode*> neighbors;
    GraphNode(int v) : val(v) {}
};

GraphNode* cloneGraph(GraphNode* node) {
    if (!node) return nullptr;
    unordered_map<GraphNode*, GraphNode*> cloneMap;
    queue<GraphNode*> q;
    q.push(node);
    cloneMap[node] = new GraphNode(node->val);

    while (!q.empty()) {
        GraphNode* curr = q.front(); q.pop();
        for (GraphNode* neighbor : curr->neighbors) {
            if (!cloneMap.count(neighbor)) {
                cloneMap[neighbor] = new GraphNode(neighbor->val);
                q.push(neighbor);
            }
            cloneMap[curr]->neighbors.push_back(cloneMap[neighbor]);
        }
    }
    return cloneMap[node];
}

// -------------------------------------------------------
// 6. STEP-BY-STEP: convert tree to graph (adjacency list)
// -------------------------------------------------------
void treeToGraph(TreeNode* root, int parent,
                 unordered_map<int, vector<int>>& adj) {
    if (!root) return;
    if (parent != -1) {
        adj[root->val].push_back(parent);
        adj[parent].push_back(root->val);
    }
    treeToGraph(root->left,  root->val, adj);
    treeToGraph(root->right, root->val, adj);
}

// Helper
TreeNode* build(vector<int>& a, int i) {
    if (i >= (int)a.size() || a[i] == -1) return nullptr;
    TreeNode* r = new TreeNode(a[i]);
    r->left  = build(a, 2*i+1);
    r->right = build(a, 2*i+2);
    return r;
}

int main() {
    //         3
    //        / \
    //       5   1
    //      / \ / \
    //     6  2 0  8
    //       / \
    //      7   4
    TreeNode* root = new TreeNode(3);
    root->left  = new TreeNode(5);
    root->right = new TreeNode(1);
    root->left->left   = new TreeNode(6);
    root->left->right  = new TreeNode(2);
    root->right->left  = new TreeNode(0);
    root->right->right = new TreeNode(8);
    root->left->right->left  = new TreeNode(7);
    root->left->right->right = new TreeNode(4);

    cout << "Nodes at distance 2 from node 5: ";
    for (int x : distanceK(root, 5, 2)) cout << x << " ";
    cout << "\n"; // 7 4 1

    cout << "Time to burn from node 2: " << timeToBurn(root, 2) << "\n"; // 7

    // Flatten test
    vector<int> arr = {1, 2, 5, 3, 4, -1, 6};
    TreeNode* flatRoot = build(arr, 0);
    flatten(flatRoot);
    cout << "Flattened (right links): ";
    TreeNode* cur = flatRoot;
    while (cur) { cout << cur->val << " "; cur = cur->right; }
    cout << "\n"; // 1 2 3 4 5 6

    // Clone
    vector<int> cloneArr = {1, 2, 3};
    TreeNode* original = build(cloneArr, 0);
    TreeNode* cloned   = cloneTree(original);
    cout << "Clone root val: " << cloned->val << " (same val, different pointer: "
         << (original != cloned) << ")\n";

    // Tree to graph
    unordered_map<int, vector<int>> adj;
    treeToGraph(root, -1, adj);
    cout << "Graph neighbors of 5: ";
    for (int x : adj[5]) cout << x << " "; cout << "\n"; // 3 6 2

    return 0;
}

/*
 * TC ANALYSIS:
 * distanceK:       O(N) - BFS over all nodes with parent map
 * timeToBurn:      O(N) - BFS level by level
 * cloneTree:       O(N)
 * flatten:         O(N) - each node visited at most twice
 * cloneGraph:      O(V + E)
 * treeToGraph:     O(N)
 *
 * SC ANALYSIS:
 * buildParentMap:  O(N)
 * BFS queue:       O(N)
 * visited set:     O(N)
 * cloneGraph map:  O(V)
 */
