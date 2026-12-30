/*
===========================================================
PROBLEM:
Problems combining mathematical properties with graph algorithms.

Patterns covered:
1. Graph where edge existence depends on math (GCD, LCM, prime, divisor)
2. Counting paths using matrix exponentiation
3. Cycle detection to find repeating sequences (Floyd's algorithm)
4. Jump game as graph reachability
5. Modular arithmetic in graph DP

===========================================================
INTUITION (How to think):

MATH-BASED EDGE EXISTENCE:
- Build graph on-the-fly: edge(u,v) exists if some math
  condition holds (GCD(u,v)>1, u divides v, |u-v|=k, etc.)
- Don't store all edges; generate neighbors dynamically.
- Use BFS/DFS on this implicit graph.

MATRIX EXPONENTIATION (count paths of length k):
- adj matrix A: A[i][j]=1 if edge i→j.
- A^k [i][j] = number of paths of exactly length k from i to j.
- Use fast matrix exponentiation: O(N³ log K).

FLOYD'S CYCLE DETECTION (fast & slow pointer):
- Used for: find cycle in linked list, find duplicate number,
  detect repeating sequence in function f(x).
- slow moves 1 step, fast moves 2 steps.
- They meet inside the cycle.
- To find cycle start: reset slow to start, advance both 1 step.

===========================================================
TIME  COMPLEXITY:
  Math graph BFS:    O(N * neighbors_per_node)
  Matrix expo:       O(N³ log K)
  Floyd's cycle:     O(N) time, O(1) space
SPACE COMPLEXITY: varies by problem
===========================================================
*/

#include <bits/stdc++.h>
using namespace std;

// ========== 1. JUMP GAME AS GRAPH REACHABILITY ==========
// Can you reach last index from 0? nums[i] = max jump length
bool canJump(vector<int>& nums) {
    int n = nums.size();
    int maxReach = 0;
    for (int i = 0; i < n; i++) {
        if (i > maxReach) return false;
        maxReach = max(maxReach, i + nums[i]);
    }
    return true;
}

// Min jumps to reach end (BFS level = jump count)
int minJumps(vector<int>& nums) {
    int n = nums.size();
    if (n == 1) return 0;
    int jumps = 0, curEnd = 0, farthest = 0;
    for (int i = 0; i < n - 1; i++) {
        farthest = max(farthest, i + nums[i]);
        if (i == curEnd) {
            jumps++;
            curEnd = farthest;
            if (curEnd >= n - 1) return jumps;
        }
    }
    return jumps;
}

// ========== 2. FLOYD'S CYCLE DETECTION ==========
// Find duplicate in array of n+1 integers, values in [1,n]
// Treat it as a linked list: index → nums[index]
int findDuplicate(vector<int>& nums) {
    int slow = nums[0], fast = nums[0];

    // Phase 1: find meeting point inside cycle
    do {
        slow = nums[slow];
        fast = nums[nums[fast]];
    } while (slow != fast);

    // Phase 2: find cycle entrance (duplicate number)
    slow = nums[0];
    while (slow != fast) {
        slow = nums[slow];
        fast = nums[fast];
    }
    return slow;
}

// General Floyd's for function f: find cycle start and length
pair<int,int> floydCycle(int x0, function<int(int)> f) {
    int slow = f(x0), fast = f(f(x0));
    while (slow != fast) { slow = f(slow); fast = f(f(fast)); }

    // Find cycle start (mu)
    int mu = 0;
    slow = x0;
    while (slow != fast) { slow = f(slow); fast = f(fast); mu++; }

    // Find cycle length (lambda)
    int lambda = 1;
    fast = f(slow);
    while (slow != fast) { fast = f(fast); lambda++; }

    return {mu, lambda}; // cycle starts at step mu, length lambda
}

// ========== 3. MATRIX EXPONENTIATION (count paths) ==========
typedef vector<vector<long long>> Matrix;
const long long MOD = 1e9 + 7;

Matrix multiply(const Matrix& A, const Matrix& B) {
    int n = A.size();
    Matrix C(n, vector<long long>(n, 0));
    for (int i = 0; i < n; i++)
        for (int k = 0; k < n; k++)
            if (A[i][k])
                for (int j = 0; j < n; j++)
                    C[i][j] = (C[i][j] + A[i][k] * B[k][j]) % MOD;
    return C;
}

Matrix matpow(Matrix A, long long p) {
    int n = A.size();
    Matrix result(n, vector<long long>(n, 0));
    for (int i = 0; i < n; i++) result[i][i] = 1; // identity

    while (p > 0) {
        if (p & 1) result = multiply(result, A);
        A = multiply(A, A);
        p >>= 1;
    }
    return result;
}

// Count paths of exactly length k from src to dst
long long countPathsOfLengthK(int n, vector<pair<int,int>>& edges, int src, int dst, long long k) {
    Matrix adj(n, vector<long long>(n, 0));
    for (auto& [u, v] : edges) { adj[u][v] = 1; adj[v][u] = 1; }
    Matrix Ak = matpow(adj, k);
    return Ak[src][dst];
}

// ========== 4. GCD GRAPH — FIND LARGEST COMPONENT ==========
// nodes 1..n, edge exists if GCD(u,v) > 1
// Use sieve + DSU: union through common prime factors
struct DSU {
    vector<int> parent, sz;
    DSU(int n) : parent(n+1), sz(n+1, 1) {
        for (int i = 0; i <= n; i++) parent[i] = i;
    }
    int find(int x) { return parent[x]==x ? x : parent[x]=find(parent[x]); }
    void unite(int u, int v) {
        u=find(u); v=find(v);
        if (u==v) return;
        if (sz[u]<sz[v]) swap(u,v);
        parent[v]=u; sz[u]+=sz[v];
    }
    int size(int x) { return sz[find(x)]; }
};

int largestGCDComponent(int n) {
    DSU dsu(n);
    // For each prime p, union all multiples of p together
    vector<bool> isComposite(n+1, false);
    for (int p = 2; p <= n; p++) {
        if (!isComposite[p]) { // p is prime
            for (int mult = 2*p; mult <= n; mult += p) {
                isComposite[mult] = true;
                dsu.unite(p, mult); // connect prime p with all its multiples
            }
        }
    }
    int ans = 0;
    for (int i = 2; i <= n; i++) ans = max(ans, dsu.size(i));
    return ans;
}

// ========== 5. MODULAR GRAPH DP ==========
// Count paths from 0 to n-1 with total weight ≡ target (mod m)
long long countPathsMod(int n, vector<vector<pair<int,int>>>& adjW, int target, int mod) {
    // dp[node][rem] = number of ways to reach node with weight sum ≡ rem (mod m)
    vector<vector<long long>> dp(n, vector<long long>(mod, 0));
    dp[0][0] = 1;

    // Topological order assumed (DAG); for general graph use different approach
    for (int u = 0; u < n; u++) {
        for (int rem = 0; rem < mod; rem++) {
            if (!dp[u][rem]) continue;
            for (auto& [v, w] : adjW[u]) {
                int newRem = (rem + w) % mod;
                dp[v][newRem] = (dp[v][newRem] + dp[u][rem]) % (long long)(1e9+7);
            }
        }
    }
    return dp[n-1][target];
}

int main() {
    // Jump game
    {
        vector<int> nums = {2,3,1,1,4};
        cout << "Can jump: " << (canJump(nums) ? "YES" : "NO") << "\n";
        cout << "Min jumps: " << minJumps(nums) << "\n";
    }

    // Floyd's duplicate
    {
        vector<int> nums = {1,3,4,2,2};
        cout << "Duplicate: " << findDuplicate(nums) << "\n";
    }

    // Matrix exponentiation
    {
        int n = 4;
        vector<pair<int,int>> edges = {{0,1},{1,2},{2,3},{3,0},{0,2}};
        cout << "Paths of length 3 from 0 to 3: "
             << countPathsOfLengthK(n, edges, 0, 3, 3) << "\n";
    }

    // GCD graph
    {
        cout << "Largest GCD component (n=20): " << largestGCDComponent(20) << "\n";
    }

    return 0;
}
