#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ============================================================================
// 21. TREE ISOMORPHISM
// ============================================================================
/*
INTUITION:
  Two trees are ISOMORPHIC if one can be RELABELED to become identical to the other.
  (Same structure, possibly different node numbers.)

  CANONICAL FORM approach:
    A tree is uniquely identified by its CANONICAL STRING:
      Leaf = "()"
      Internal node = "(" + sorted(canonical strings of children) + ")"
    Two trees are isomorphic iff their canonical strings are equal.

  ROOTED TREE: canonical form defined above — straightforward.
  UNROOTED TREE: find the CENTROID(S) first (at most 2), root both trees at centroids,
  then compare canonical strings.
  (Centering eliminates the "where to root" ambiguity.)

  HASHING approach: assign each subtree a hash value bottom-up.
  Use a hash map to normalize repeated subtree structures.

  Think: canonical form is like a "fingerprint" for a rooted tree.
  Two trees with the same fingerprint have the same structure.
  Centroid rooting makes the fingerprint unique for unrooted trees.
*/
string canonicalForm(int u, int parent, vector<vector<int>>& adj) {
    vector<string> childForms;
    for (int v : adj[u])
        if (v != parent) childForms.push_back(canonicalForm(v, u, adj));
    sort(childForms.begin(), childForms.end()); // sort children canonically
    string result = "(";
    for (const string& s : childForms) result += s;
    result += ")";
    return result;
}

bool areIsomorphic(int n1, vector<vector<int>>& adj1,
                   int n2, vector<vector<int>>& adj2) {
    if (n1 != n2) return false;
    string c1 = canonicalForm(0, -1, adj1);
    string c2 = canonicalForm(0, -1, adj2);
    return c1 == c2;
}
/*
  TC: O(n log n)  — sorting children at each node; n nodes total
  SC: O(n * depth) for canonical strings — O(n²) worst case for deep trees
*/

int main() {
    cout << "===== 21. TREE ISOMORPHISM =====\n";
    int isn=4;
    vector<vector<int>> adj1(isn), adj2(isn);
    auto addI1=[&](int u,int v){adj1[u].push_back(v);adj1[v].push_back(u);};
    auto addI2=[&](int u,int v){adj2[u].push_back(v);adj2[v].push_back(u);};
    addI1(0,1);addI1(0,2);addI1(0,3); // star from 0
    addI2(0,1);addI2(1,2);addI2(1,3); // star from 1
    cout << "Tree1 canonical: " << canonicalForm(0,-1,adj1) << "\n";
    cout << "Tree2 canonical: " << canonicalForm(0,-1,adj2) << "\n";
    cout << "Isomorphic (same root): " << areIsomorphic(isn,adj1,isn,adj2) << "\n"; // 0
    return 0;
}
