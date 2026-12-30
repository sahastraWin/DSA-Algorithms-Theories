/*
===========================================================
PROBLEM:
Advanced applications of Topological Sort (Kahn's Algorithm):

1. All topological orderings (backtracking)
2. Lexicographically smallest topological sort
3. Unique topological sort detection
4. Topological sort on DAG for DP (Longest path, etc.)
5. Alien Dictionary — deduce character ordering from sorted words
6. Course schedule with time constraints

===========================================================
INTUITION (How to think):

KAHN'S CORE IDEA RECAP:
- In-degree 0 node = no prerequisite → safe to schedule.
- After scheduling u, decrement neighbors' in-degrees.
- If neighbor's in-degree hits 0, it's now schedulable.

LEXICOGRAPHICALLY SMALLEST:
- Use a min-heap (priority_queue with greater<>) instead of
  regular queue → always pick the smallest available node.

UNIQUE TOPOLOGICAL ORDER:
- At every step, if the queue has exactly 1 node → unique choice.
- If queue ever has 2+ nodes → multiple orderings possible.
- After processing, if processed count < n → cycle exists.

ALL TOPOLOGICAL ORDERINGS:
- Backtracking: at each step, try all nodes with in-degree 0.
- After choosing one, reduce neighbors' in-degrees, recurse,
  then undo (backtrack) by restoring in-degrees.

ALIEN DICTIONARY:
- Compare adjacent words in sorted list: find first differing
  character → that gives us an ordering (char[i] before char[j]).
- Build graph of character orderings, then topological sort.

===========================================================
TIME  COMPLEXITY:
  Lex smallest:  O((V+E) log V) — due to priority queue
  All orderings: O(V! * (V+E)) worst case (exponential)
  Alien dict:    O(C + N*L) where C=unique chars, N=words, L=avg len
SPACE COMPLEXITY: O(V + E)
===========================================================
*/

#include <bits/stdc++.h>
using namespace std;

// ========== 1. LEXICOGRAPHICALLY SMALLEST TOPO SORT ==========
vector<int> lexSmallestTopo(int n, vector<vector<int>>& adj) {
    vector<int> inDeg(n, 0);
    for (int u = 0; u < n; u++)
        for (int v : adj[u]) inDeg[v]++;

    priority_queue<int, vector<int>, greater<int>> pq; // min-heap
    for (int i = 0; i < n; i++)
        if (inDeg[i] == 0) pq.push(i);

    vector<int> order;
    while (!pq.empty()) {
        int u = pq.top(); pq.pop();
        order.push_back(u);
        for (int v : adj[u]) {
            inDeg[v]--;
            if (inDeg[v] == 0) pq.push(v);
        }
    }
    if ((int)order.size() != n) return {}; // cycle
    return order;
}

// ========== 2. UNIQUE TOPOLOGICAL ORDER CHECK ==========
// Returns the unique order if it exists, else empty
vector<int> uniqueTopoOrder(int n, vector<vector<int>>& adj) {
    vector<int> inDeg(n, 0);
    for (int u = 0; u < n; u++)
        for (int v : adj[u]) inDeg[v]++;

    queue<int> q;
    for (int i = 0; i < n; i++)
        if (inDeg[i] == 0) q.push(i);

    vector<int> order;
    while (!q.empty()) {
        if (q.size() > 1) return {}; // ambiguous — not unique
        int u = q.front(); q.pop();
        order.push_back(u);
        for (int v : adj[u]) {
            inDeg[v]--;
            if (inDeg[v] == 0) q.push(v);
        }
    }
    if ((int)order.size() != n) return {}; // cycle
    return order;
}

// ========== 3. ALL TOPOLOGICAL ORDERINGS (BACKTRACKING) ==========
void allTopoUtil(int n, vector<vector<int>>& adj, vector<int>& inDeg,
                 vector<bool>& visited, vector<int>& current,
                 vector<vector<int>>& result) {
    if ((int)current.size() == n) {
        result.push_back(current);
        return;
    }
    for (int i = 0; i < n; i++) {
        if (!visited[i] && inDeg[i] == 0) {
            // Choose node i
            visited[i] = true;
            current.push_back(i);
            for (int v : adj[i]) inDeg[v]--;

            allTopoUtil(n, adj, inDeg, visited, current, result);

            // Undo (backtrack)
            for (int v : adj[i]) inDeg[v]++;
            current.pop_back();
            visited[i] = false;
        }
    }
}

vector<vector<int>> allTopoOrders(int n, vector<vector<int>>& adj) {
    vector<int> inDeg(n, 0);
    for (int u = 0; u < n; u++)
        for (int v : adj[u]) inDeg[v]++;

    vector<bool> visited(n, false);
    vector<int> current;
    vector<vector<int>> result;
    allTopoUtil(n, adj, inDeg, visited, current, result);
    return result;
}

// ========== 4. LONGEST PATH IN DAG (TOPO DP) ==========
int longestPathDAG(int n, vector<vector<pair<int,int>>>& adjW) {
    // Build plain adj for topo sort
    vector<vector<int>> adj(n);
    vector<int> inDeg(n, 0);
    for (int u = 0; u < n; u++)
        for (auto& [v, w] : adjW[u]) { adj[u].push_back(v); inDeg[v]++; }

    // Kahn's topo sort
    queue<int> q;
    for (int i = 0; i < n; i++) if (inDeg[i] == 0) q.push(i);

    vector<int> dp(n, 0); // dp[u] = longest path ending at u
    int ans = 0;

    while (!q.empty()) {
        int u = q.front(); q.pop();
        ans = max(ans, dp[u]);
        for (auto& [v, w] : adjW[u]) {
            dp[v] = max(dp[v], dp[u] + w);
            if (--inDeg[v] == 0) q.push(v);
        }
    }
    return ans;
}

// ========== 5. ALIEN DICTIONARY ==========
string alienOrder(vector<string>& words) {
    // Find all unique characters
    unordered_map<char, unordered_set<char>> adj;
    unordered_map<char, int> inDeg;

    for (string& word : words)
        for (char c : word)
            if (!inDeg.count(c)) { inDeg[c] = 0; adj[c]; }

    // Compare adjacent words to extract ordering
    for (int i = 0; i < (int)words.size() - 1; i++) {
        string& w1 = words[i], &w2 = words[i+1];
        int len = min(w1.size(), w2.size());
        // Prefix check: if w1 is longer and is a prefix of w2 → invalid
        if (w1.size() > w2.size() && w1.substr(0, len) == w2.substr(0, len))
            return "";
        for (int j = 0; j < (int)len; j++) {
            if (w1[j] != w2[j]) {
                if (!adj[w1[j]].count(w2[j])) {
                    adj[w1[j]].insert(w2[j]);
                    inDeg[w2[j]]++;
                }
                break; // only first differing char matters
            }
        }
    }

    // Kahn's topo sort on character graph
    queue<char> q;
    for (auto& [c, deg] : inDeg)
        if (deg == 0) q.push(c);

    string result = "";
    while (!q.empty()) {
        char c = q.front(); q.pop();
        result += c;
        for (char nb : adj[c]) {
            inDeg[nb]--;
            if (inDeg[nb] == 0) q.push(nb);
        }
    }

    return (int)result.size() == (int)inDeg.size() ? result : ""; // "" = cycle
}

// ========== 6. COURSE SCHEDULE WITH TIMES ==========
// Each course has duration, prerequisites must finish before it starts
// Find earliest time each course can start
vector<int> courseScheduleTimes(int n, vector<vector<pair<int,int>>>& adjW) {
    // adjW[u] = {v, duration_of_u} meaning u must finish before v starts
    vector<int> inDeg(n, 0);
    for (int u = 0; u < n; u++)
        for (auto& [v, w] : adjW[u]) inDeg[v]++;

    queue<int> q;
    vector<int> start(n, 0); // earliest start time
    for (int i = 0; i < n; i++) if (inDeg[i] == 0) q.push(i);

    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (auto& [v, duration] : adjW[u]) {
            start[v] = max(start[v], start[u] + duration);
            if (--inDeg[v] == 0) q.push(v);
        }
    }
    return start;
}

int main() {
    // Lex smallest topo
    {
        int n = 6;
        vector<vector<int>> adj(n);
        adj[5].push_back(2); adj[5].push_back(0);
        adj[4].push_back(0); adj[4].push_back(1);
        adj[2].push_back(3); adj[3].push_back(1);
        auto res = lexSmallestTopo(n, adj);
        cout << "Lex smallest topo: ";
        for (int x : res) cout << x << " ";
        cout << "\n";
    }

    // Unique topo
    {
        int n = 4;
        vector<vector<int>> adj(n);
        adj[0].push_back(1); adj[1].push_back(2); adj[2].push_back(3);
        auto res = uniqueTopoOrder(n, adj);
        cout << "Unique topo (chain): ";
        for (int x : res) cout << x << " ";
        cout << "\n";
    }

    // All orderings
    {
        int n = 3;
        vector<vector<int>> adj(n);
        adj[0].push_back(2); adj[1].push_back(2);
        auto all = allTopoOrders(n, adj);
        cout << "All topo orders (" << all.size() << " total):\n";
        for (auto& ord : all) {
            for (int x : ord) cout << x << " "; cout << "\n";
        }
    }

    // Alien dictionary
    {
        vector<string> words = {"wrt","wrf","er","ett","rftt"};
        cout << "Alien order: " << alienOrder(words) << "\n";
    }

    // Longest path in DAG
    {
        int n = 5;
        vector<vector<pair<int,int>>> adjW(n);
        adjW[0].push_back({1,3}); adjW[0].push_back({2,2});
        adjW[1].push_back({3,4}); adjW[2].push_back({3,1});
        adjW[3].push_back({4,2});
        cout << "Longest DAG path: " << longestPathDAG(n, adjW) << "\n";
    }

    return 0;
}
