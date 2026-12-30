#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ============================================================================
// 3. EULER TOUR
// ============================================================================
/*
INTUITION:
  An Euler Tour "flattens" a tree into a 1D array by recording every
  node TWICE — once when you ENTER it, once when you EXIT it.

  During DFS from root:
    When you arrive at node u → record in[u] = current timer++.
    Recurse on all children.
    When you leave node u → record out[u] = current timer++.

  MAGICAL PROPERTY: the subtree of node u corresponds to the CONTIGUOUS
  segment [in[u], out[u]] in the euler tour array.
  This lets you run ANY range query algorithm (segment tree, BIT, sparse table)
  on tree paths and subtrees!

  APPLICATIONS:
    - LCA in O(1) via range minimum query.
    - Subtree sum queries: sum of values in subtree of u = range sum [in[u], out[u]].
    - Mo's algorithm on trees.
    - HLD + segment tree path queries.

  Think: DFS writes an "entry-exit log." Every subtree is a contiguous block
  in this log. A subtree query becomes a range query on a flat array.
*/
int eulerTimer = 0;
vector<int> eulerIn, eulerOut, eulerTour;

void eulerDFS(int u, int parent, vector<vector<int>>& adj, vector<int>& val) {
    eulerIn[u]  = eulerTimer;
    eulerTour[eulerTimer++] = u; // entry: record node index
    for (int v : adj[u]) {
        if (v != parent)
            eulerDFS(v, u, adj, val);
    }
    eulerOut[u] = eulerTimer - 1; // last position belonging to u's subtree
}

void buildEulerTour(int n, int root, vector<vector<int>>& adj, vector<int>& val) {
    eulerIn.assign(n, 0); eulerOut.assign(n, 0);
    eulerTour.assign(n, 0);
    eulerTimer = 0;
    eulerDFS(root, -1, adj, val);
}
/*
  TC: O(n) — single DFS
  SC: O(n) — in/out/tour arrays
*/

int main() {
    cout << "===== 3. EULER TOUR =====\n";
    int en=5; vector<vector<int>> eadj(en);
    auto addU=[&](int u,int v){eadj[u].push_back(v);eadj[v].push_back(u);};
    addU(0,1);addU(0,2);addU(1,3);addU(1,4);
    vector<int> ev(en,0);
    buildEulerTour(en,0,eadj,ev);
    cout << "Euler in[]:  "; for(int i=0;i<en;i++) cout<<eulerIn[i]<<" ";  cout<<"\n";
    cout << "Euler out[]: "; for(int i=0;i<en;i++) cout<<eulerOut[i]<<" "; cout<<"\n";
    return 0;
}
