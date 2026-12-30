/*
===========================================================
PROBLEM:
Advanced Union-Find (DSU) applications:

1. DSU with rollback (offline queries, persistent DSU)
2. DSU on tree (small-to-large merging)
3. Online connectivity queries with edge additions and deletions
4. Accounts merge (group strings by connected component)
5. Satisfiability of equality/inequality equations
6. Number of islands II (dynamic island growth)

===========================================================
INTUITION (How to think):

ACCOUNTS MERGE:
- Each email is a node; accounts that share an email are connected.
- Union all emails within the same account.
- Group emails by their root (component); sort each group.
- The account name comes from the original list.

EQUATION SATISFIABILITY (LC 990):
- Process all "==" equations first → union those variables.
- Then check "!=" equations: if two variables in the same
  component are said to be unequal → contradiction → false.

DSU ON TREE (Heavy-Light / Small-to-Large):
- Merge smaller sets into larger sets (union by size).
- Each element moves to a larger set → moves at most log(N) times.
- Total operations: O(N log N) even without path compression.
- Used for: count distinct elements in each subtree,
  find most frequent element in subtree, etc.

NUMBER OF ISLANDS II:
- Start with empty grid; land cells are added one by one.
- After each addition, update island count:
  +1 for the new cell, then -1 for each unique neighboring island merged.

DSU WITH ROLLBACK:
- For offline queries that need undo (e.g., remove edge).
- Use union by rank WITHOUT path compression (path compression
  makes rollback impossible since it alters parent pointers).
- Store (old_parent, old_rank) before each union; restore on rollback.

===========================================================
TIME  COMPLEXITY:
  Basic DSU:        O(α(N)) per op
  DSU on tree:      O(N log N)
  DSU with rollback:O(log N) per op (no path compression)
  Accounts merge:   O(N * L * α(N)) where L = avg emails per account
SPACE COMPLEXITY: O(N) for all variants
===========================================================
*/

#include <bits/stdc++.h>
using namespace std;

// ========== BASE DSU ==========
struct DSU {
    vector<int> parent, rank_, size_;
    int components;
    DSU(int n) : parent(n), rank_(n, 0), size_(n, 1), components(n) {
        for (int i = 0; i < n; i++) parent[i] = i;
    }
    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }
    bool unite(int u, int v) {
        u = find(u); v = find(v);
        if (u == v) return false;
        if (rank_[u] < rank_[v]) swap(u, v);
        parent[v] = u;
        size_[u] += size_[v];
        if (rank_[u] == rank_[v]) rank_[u]++;
        components--;
        return true;
    }
    bool connected(int u, int v) { return find(u) == find(v); }
    int getSize(int u) { return size_[find(u)]; }
};

// ========== 1. ACCOUNTS MERGE ==========
vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
    unordered_map<string, int> emailToId; // email → node id
    int id = 0;

    for (auto& acc : accounts) {
        for (int i = 1; i < (int)acc.size(); i++) {
            if (!emailToId.count(acc[i]))
                emailToId[acc[i]] = id++;
        }
    }

    DSU dsu(id);

    // Union all emails in the same account
    for (auto& acc : accounts) {
        for (int i = 2; i < (int)acc.size(); i++) {
            dsu.unite(emailToId[acc[1]], emailToId[acc[i]]);
        }
    }

    // Group emails by root
    unordered_map<int, set<string>> rootToEmails;
    unordered_map<int, string> rootToName;
    for (auto& acc : accounts) {
        int root = dsu.find(emailToId[acc[1]]);
        rootToName[root] = acc[0];
        for (int i = 1; i < (int)acc.size(); i++)
            rootToEmails[root].insert(acc[i]);
    }

    vector<vector<string>> result;
    for (auto& [root, emails] : rootToEmails) {
        vector<string> merged = {rootToName[root]};
        for (const string& e : emails) merged.push_back(e);
        result.push_back(merged);
    }
    return result;
}

// ========== 2. EQUATION SATISFIABILITY ==========
bool equationsPossible(vector<string>& equations) {
    DSU dsu(26); // 26 letters

    // First pass: process all "==" equations
    for (auto& eq : equations) {
        if (eq[1] == '=') { // "a==b"
            dsu.unite(eq[0]-'a', eq[3]-'a');
        }
    }

    // Second pass: check "!=" equations
    for (auto& eq : equations) {
        if (eq[1] == '!') { // "a!=b"
            if (dsu.connected(eq[0]-'a', eq[3]-'a'))
                return false; // contradiction
        }
    }
    return true;
}

// ========== 3. NUMBER OF ISLANDS II ==========
// Grid starts empty; add land cells one by one; track island count
vector<int> numIslandsII(int R, int C, vector<pair<int,int>>& positions) {
    int total = R * C;
    DSU dsu(total);
    vector<bool> isLand(total, false);
    int islandCount = 0;
    vector<int> result;

    int dr[] = {-1,1,0,0};
    int dc[] = {0,0,-1,1};

    auto idx = [&](int r, int c) { return r * C + c; };

    for (auto& [r, c] : positions) {
        int cur = idx(r, c);
        if (isLand[cur]) { // duplicate position
            result.push_back(islandCount);
            continue;
        }
        isLand[cur] = true;
        islandCount++; // new island

        for (int i = 0; i < 4; i++) {
            int nr = r+dr[i], nc = c+dc[i];
            if (nr>=0 && nr<R && nc>=0 && nc<C && isLand[idx(nr,nc)]) {
                if (dsu.unite(cur, idx(nr,nc)))
                    islandCount--; // merged two islands
            }
        }
        result.push_back(islandCount);
    }
    return result;
}

// ========== 4. DSU WITH ROLLBACK (no path compression) ==========
struct DSURollback {
    vector<int> parent, rank_;
    vector<pair<pair<int,int>,pair<int,int>>> history; // {(u,pu),(v,pv)} for undo

    DSURollback(int n) : parent(n), rank_(n, 0) {
        for (int i = 0; i < n; i++) parent[i] = i;
    }

    int find(int x) { // NO path compression for rollback
        while (parent[x] != x) x = parent[x];
        return x;
    }

    bool unite(int u, int v) {
        u = find(u); v = find(v);
        if (u == v) {
            history.push_back({{-1,-1},{-1,-1}}); // no-op marker
            return false;
        }
        if (rank_[u] < rank_[v]) swap(u, v);
        // Save state before modification
        history.push_back({{u, rank_[u]}, {v, parent[v]}});
        parent[v] = u;
        if (rank_[u] == rank_[v]) rank_[u]++;
        return true;
    }

    void rollback() {
        if (history.empty()) return;
        auto [pu, pv] = history.back();
        history.pop_back();
        if (pu.first == -1) return; // no-op
        rank_[pu.first] = pu.second; // restore rank
        parent[pv.first] = pv.second; // restore parent
    }

    bool connected(int u, int v) { return find(u) == find(v); }
};

// ========== 5. DSU SMALL-TO-LARGE MERGE (on sets) ==========
// For each node in tree, maintain a set of values in its subtree
// After DFS, we can answer: how many distinct values in subtree?
int n_tree;
vector<int> val_tree;
vector<vector<int>> children;
vector<int> subtreeDistinct;

// Small-to-large: merge smaller set into larger
void dfsSmallLarge(int u, unordered_map<int, set<int>>& nodeSet) {
    nodeSet[u] = {val_tree[u]};

    for (int v : children[u]) {
        dfsSmallLarge(v, nodeSet);

        // Merge smaller into larger
        if (nodeSet[u].size() < nodeSet[v].size())
            swap(nodeSet[u], nodeSet[v]);
        for (int x : nodeSet[v])
            nodeSet[u].insert(x);
        nodeSet.erase(v); // free memory
    }

    subtreeDistinct[u] = nodeSet[u].size();
}

int main() {
    // Accounts merge
    {
        vector<vector<string>> accounts = {
            {"John","johnsmith@mail.com","john_newyork@mail.com"},
            {"John","johnsmith@mail.com","john00@mail.com"},
            {"Mary","mary@mail.com"},
            {"John","johnnybravo@mail.com"}
        };
        auto merged = accountsMerge(accounts);
        cout << "Merged accounts: " << merged.size() << " accounts\n";
        for (auto& acc : merged) {
            cout << acc[0] << ": ";
            for (int i = 1; i < (int)acc.size(); i++) cout << acc[i] << " ";
            cout << "\n";
        }
    }

    // Equation satisfiability
    {
        vector<string> eq = {"a==b","b!=c","b==c"};
        cout << "Equations possible: "
             << (equationsPossible(eq) ? "YES" : "NO") << "\n";
    }

    // Number of islands II
    {
        vector<pair<int,int>> pos = {{0,0},{0,1},{1,2},{2,1},{1,1}};
        auto res = numIslandsII(3, 3, pos);
        cout << "Islands after each addition: ";
        for (int x : res) cout << x << " ";
        cout << "\n";
    }

    // DSU with rollback
    {
        DSURollback dsu(5);
        dsu.unite(0,1);
        dsu.unite(1,2);
        cout << "0-2 connected: " << (dsu.connected(0,2) ? "YES" : "NO") << "\n";
        dsu.rollback(); // undo unite(1,2)
        cout << "After rollback 0-2: " << (dsu.connected(0,2) ? "YES" : "NO") << "\n";
    }

    return 0;
}
