#include <bits/stdc++.h>
using namespace std;

const long long NEG = LLONG_MIN / 4;
int n, W;
vector<int> children[505];
int weight[505], value[505];

vector<long long> dfsKnapsack(int node) {
    // current[w] = best value with this node selected and exact weight w
    vector<long long> current(W + 1, NEG);
    if (weight[node] <= W) current[weight[node]] = value[node];

    for (int child : children[node]) {
        vector<long long> childDp = dfsKnapsack(child);

        vector<long long> merged = current; // option: skip the child entirely
        for (int w1 = 0; w1 <= W; w1++) {
            if (current[w1] == NEG) continue;
            for (int w2 = 1; w1 + w2 <= W; w2++) {
                if (childDp[w2] == NEG) continue;
                merged[w1 + w2] = max(merged[w1 + w2], current[w1] + childDp[w2]);
            }
        }
        current = merged;
    }
    return current;
}

int main() {
    n = 4; W = 4;
    int weights[4] = {1, 2, 3, 1};
    int values[4] = {1, 6, 5, 10};
    for (int i = 0; i < n; i++) { weight[i] = weights[i]; value[i] = values[i]; }

    // Tree: 0 -> {1, 2}, 1 -> {3}
    children[0] = {1, 2};
    children[1] = {3};

    vector<long long> rootDp = dfsKnapsack(0);
    long long best = 0;
    for (int w = 0; w <= W; w++) best = max(best, rootDp[w]);

    cout << best << "\n"; // 17 (nodes 0, 1, 3 with total weight 4)
    return 0;
}

/*
🧠 INTUITION:
Choosing a node forces its parent, so any valid choice is a connected piece
containing the root. At every node we run a small knapsack over its children:
each child is either left out or contributes a "rooted-at-child" selection.

⏱️ TC / SC:
Time O(n * W^2) with this simple merge (O(n * W) with subtree-size bounding)
Space O(n * W) across the recursion
*/
