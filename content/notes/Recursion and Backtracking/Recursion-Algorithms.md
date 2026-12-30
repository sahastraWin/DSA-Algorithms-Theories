# 📘 Recursion & Backtracking — Algorithms and Programs

> 🎯 After these notes you can code 15 recursive techniques, including meet in the middle, dancing links, iterative deepening and alpha-beta pruning.

## 🗺️ Roadmap

```mermaid
flowchart LR
  A["Basics: 1-4"] --> B["Classic backtracking: 5-8"]
  B --> C["Pruning, bitmask: 9, 11"]
  C --> D["Meet in the middle, DLX: 10, 12"]
  C --> E["IDDFS, alpha-beta: 13, 14"]
  A --> F["Memoization: 15"]
```

## 🟡 RECURSION BASICS

### 1. Factorial / Fibonacci

**Theory:** The gateway to understanding recursion. Every recursive function needs:

- 🔴 Base case — the simplest input where you return directly (no recursion)
- 🔵 Recursive case — reduce the problem to a smaller version of itself
- ✅ Progress — each call must move closer to the base case or it never terminates

Factorial — linear recursion, one call per level:

```cpp
int fact(int n) {
    if(n <= 1) return 1;       // base case
    return n * fact(n-1);      // recursive case
}
```

Fibonacci — tree recursion, two calls per level:

```cpp
int fib(int n) {
    if(n <= 1) return n;       // base cases: fib(0)=0, fib(1)=1
    return fib(n-1) + fib(n-2);
}
```

> ⚠️ Naive Fibonacci is O(2ⁿ) — exponential! Use memoization (see topic 14) → O(n). 🧠 Factorial call stack depth = n. Stack overflow risk for large n → use iteration.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Recursion and Backtracking/Exercises/01_Factorial_Fibonacci.cpp`

```cpp file="Recursion and Backtracking/Exercises/01_Factorial_Fibonacci.cpp"
```

### 2. Tail Recursion

**Theory:** A recursive call is tail recursive if it is the very last operation in the function — no pending work remains after the call returns. Compilers can optimize tail calls into a loop (Tail Call Optimization = TCO), making space O(1) instead of O(n). C++ doesn't guarantee TCO but GCC often applies it with -O2.

NOT tail recursive (multiplication pending after call):

```cpp
int fact(int n) { return n * fact(n-1); } // ❌ pending: n * (...)
```

Tail recursive (accumulator carries the result):

```cpp
int fact(int n, int acc = 1) {
    if(n <= 1) return acc;
    return fact(n-1, n * acc); // ✅ last op is the call itself
}
```

**Fibonacci tail recursive:**

```cpp
int fib(int n, int a = 0, int b = 1) {
    if(n == 0) return a;
    return fib(n-1, b, a+b); // ✅ accumulates in a,b
}
```

> 💡 Rule: if you need to do something with the return value, it's not tail recursive. If you just return the recursive call, it is.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Recursion and Backtracking/Exercises/02_TailRecursion.cpp`

```cpp file="Recursion and Backtracking/Exercises/02_TailRecursion.cpp"
```

### 3. Master Theorem

**Theory:** Solves recurrences of the form T(n) = aT(n/b) + f(n) where:

- a = number of subproblems
- b = factor by which input shrinks
- f(n) = work done outside recursive calls

Compare f(n) with n^(log\_b a) = the watershed function:

| Case | Condition | Result |
|---|---|---|
| Case 1 | f(n) = O(n^(log\_b a - ε)) | T(n) = Θ(n^log\_b a) — recursion dominates |
| Case 2 | f(n) = Θ(n^(log\_b a) · logᵏn) | T(n) = Θ(n^log\_b a · log^(k+1) n) — tied |
| Case 3 | f(n) = Ω(n^(log\_b a + ε)) | T(n) = Θ(f(n)) — root dominates |

**Common examples:**

```text
Merge Sort:   T(n) = 2T(n/2) + O(n)   → log_2(2)=1, f(n)=n¹ → Case 2 → O(n log n)
Binary Search:T(n) = T(n/2) + O(1)    → log_2(1)=0, f(n)=1 → Case 2 → O(log n)
Strassen:     T(n) = 7T(n/2) + O(n²)  → log_2(7)≈2.81 > 2 → Case 1 → O(n^2.81)
Quick Sort:   T(n) = 2T(n/2) + O(n)   → same as Merge → O(n log n) [avg]
```

> ⚠️ Master theorem does NOT apply when: subproblems are unequal size, f(n) is not polynomial, or a < 1.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Recursion and Backtracking/Exercises/03_MasterTheorem.cpp`

```cpp file="Recursion and Backtracking/Exercises/03_MasterTheorem.cpp"
```

#### 🎤 Interview Q&A

**❓ Use the master theorem on merge sort, binary search and Strassen.**

For T(n) = a·T(n/b) + f(n), compare f(n) with n^(log_b a). Merge sort has a = 2, b = 2, so n^1 equals f(n) = n: case 2, O(n log n). Binary search has a = 1, b = 2, so n^0 = 1 equals f(n) = 1: O(log n). Strassen has a = 7, b = 2, n^2.81 is larger than f(n) = n²: case 1, O(n^2.81). The theorem does not apply when parts have different sizes, as in T(n) = T(n/3) + T(2n/3) + n, or when the size shrinks by subtraction; then I draw the recursion tree.

### 4. Recursion Tree

**Theory:** Visual tool to analyze time complexity by drawing the call tree. Each node = one function call. Width at level k = branching\_factor^k. Work per node = local work at that level. Sum all levels.

Fibonacci Recursion Tree (n=5):

```text
                    fib(5)
                 /          \
           fib(4)            fib(3)
          /      \          /      \
       fib(3)  fib(2)   fib(2)  fib(1)
       /   \   /   \    /   \
    fib(2)fib(1)fib(1)fib(0)fib(1)fib(0)
    /  \
 fib(1)fib(0)
```

Branches = 2, Depth = n → 2ⁿ leaves → O(2ⁿ). Many calls repeated (fib(3) called twice)!

Merge Sort Recursion Tree (n=8):

```text
Level 0: [0..7]                  → n work (merge)
Level 1: [0..3]  [4..7]          → n/2+n/2 = n work
Level 2: [0..1][2..3][4..5][6..7]→ 4×n/4 = n work
Level 3: 8 single elements        → n×O(1) = n work
Total levels = log n → n × log n = O(n log n)
```

> 🧠 Key insight: at every level of Merge Sort, total merge work = n. log n levels → O(n log n).

**Recursion Tree Analysis Steps:**

```text
1. Draw first 2-3 levels
2. Identify: branching factor (a), shrink factor (b), work per node (f)
3. Level k has: aᵏ nodes, each doing f(n/bᵏ) work
4. Total levels: log_b(n)
5. Sum geometric series of work across all levels
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Recursion and Backtracking/Exercises/04_RecursionTree.cpp`

```cpp file="Recursion and Backtracking/Exercises/04_RecursionTree.cpp"
```

## 🟠 CLASSIC BACKTRACKING

### 5. N-Queens Problem

**Theory:** Place N queens on N×N board so no two attack each other (same row/col/diagonal). Classic constraint satisfaction via backtracking: try placing queen in each column of current row, check if safe, recurse to next row, undo (backtrack) if no placement works. State restoration is the key — board must look exactly as before when we backtrack.

```cpp
bool isSafe(vector<int>& cols, int row, int col) {
    for(int r = 0; r < row; r++)
        if(cols[r]==col || abs(cols[r]-col)==abs(r-row)) return false;
    return true;
}
void solve(int row, int n, vector<int>& cols, int& cnt) {
    if(row == n) { cnt++; return; }
    for(int col = 0; col < n; col++)
        if(isSafe(cols, row, col)) {
            cols[row] = col;           // place
            solve(row+1, n, cols, cnt);
            cols[row] = -1;            // backtrack (restore)
        }
}
```

**Optimized with bitmasks (fastest):**

```cpp
void queens(int row, int n, int cols, int diag1, int diag2, int& cnt) {
    if(row == n) { cnt++; return; }
    int avail = ((1<<n)-1) & ~(cols|diag1|diag2); // available columns
    while(avail) {
        int bit = avail & (-avail);    // pick lowest available
        avail &= avail-1;
        queens(row+1, n, cols|bit, (diag1|bit)<<1, (diag2|bit)>>1, cnt);
    }
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Recursion and Backtracking/Exercises/05_NQueens.cpp`

```cpp file="Recursion and Backtracking/Exercises/05_NQueens.cpp"
```

### 6. Sudoku Solver

**Theory:** Fill 9×9 grid with digits 1-9 where each row, column, and 3×3 box contains each digit exactly once. Backtracking: find empty cell, try digits 1-9, check row/col/box constraints, recurse, backtrack if stuck. Bitmask for O(1) constraint checking per cell.

```cpp
bool solve(vector<vector<int>>& board, int row[], int col[], int box[]) {
    for(int i=0;i<9;i++) for(int j=0;j<9;j++) {
        if(board[i][j]) continue;
        int b = (i/3)*3 + j/3;
        for(int d=1;d<=9;d++) {
            int bit = 1<<d;
            if(row[i]&bit || col[j]&bit || box[b]&bit) continue;
            board[i][j]=d; row[i]|=bit; col[j]|=bit; box[b]|=bit;
            if(solve(board,row,col,box)) return true;
            board[i][j]=0; row[i]^=bit; col[j]^=bit;
box[b]^=bit; // backtrack
        }
        return false; // no digit works → backtrack
    }
    return true; // all cells filled
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Recursion and Backtracking/Exercises/06_SudokuSolver.cpp`

```cpp file="Recursion and Backtracking/Exercises/06_SudokuSolver.cpp"
```

### 7. Rat in a Maze

**Theory:** Find all paths from (0,0) to (n-1,n-1) in a grid where 1=open, 0=blocked. Move in 4 directions (or 8). Mark cell as visited before recursing, unmark on backtrack. Builds intuition for state marking + restoration pattern.

```cpp
int dx[]={0,0,1,-1}, dy[]={1,-1,0,0};
char dir[]={'R','L','D','U'};
void solve(vector<vector<int>>& maze, int x, int y, int n, string path, vector<string>& res) {
    if(x==n-1 && y==n-1) { res.push_back(path); return; }
    maze[x][y] = 0; // mark visited
    for(int d=0;d<4;d++) {
        int nx=x+dx[d], ny=y+dy[d];
        if(nx>=0&&nx<n&&ny>=0&&ny<n&&maze[nx][ny]==1)
            solve(maze,nx,ny,n,path+dir[d],res);
    }
    maze[x][y] = 1; // backtrack (unmark)
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Recursion and Backtracking/Exercises/07_RatInAMaze.cpp`

```cpp file="Recursion and Backtracking/Exercises/07_RatInAMaze.cpp"
```

### 8. Subsets / Permutations

**Theory:** Two fundamental combinatorial generation problems.

Subsets (Power set, 2ⁿ subsets): At each index, two choices — include or exclude. Recursion tree is a binary tree of depth n.

```cpp
void subsets(vector<int>& a, int i, vector<int>& cur, vector<vector<int>>& res) {
    if(i == a.size()) { res.push_back(cur); return; }
    cur.push_back(a[i]); subsets(a,i+1,cur,res); // include
    cur.pop_back();       subsets(a,i+1,cur,res); // exclude
}
```

Permutations (n! permutations): Swap current position with every later position, recurse, swap back.

```cpp
void permutations(vector<int>& a, int i, vector<vector<int>>& res) {
    if(i == a.size()) { res.push_back(a); return; }
    for(int j=i; j<a.size(); j++) {
        swap(a[i], a[j]);          // choose
        permutations(a, i+1, res);
        swap(a[i], a[j]);          // unchoose (backtrack)
    }
}
```

> 🧠 Subsets with duplicates: sort first, skip a[i]==a[i-1] at same recursion level. Permutations with duplicates: use a frequency map instead of swap.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Recursion and Backtracking/Exercises/08_Subsets_Permutations.cpp`

```cpp file="Recursion and Backtracking/Exercises/08_Subsets_Permutations.cpp"
```

## 🔴 ADVANCED CP

### 9. Pruning

**Theory:** Cut off branches of the search tree that are guaranteed to not lead to a valid/optimal solution — before fully exploring them. The earlier you prune, the more time saved. Types:

- 🔴 Feasibility Pruning: Current state already violates constraints → stop
- 🟠 Optimality Pruning: Current partial solution can't beat best found → stop
- 🟡 Symmetry Pruning: Avoid exploring symmetric states
- 🟢 Bound Pruning: Compute upper/lower bound; prune if bound is worse than best

```cpp
// Example: subset sum with pruning
void subsetSum(vector<int>& a, int i, int curr, int target, int remaining) {
    if(curr == target) { /* found */ return; }
    if(i == a.size()) return;
    if(curr + remaining < target) return;  // 🔴 PRUNE: even taking all remaining can't reach target
    if(curr > target) return;              // 🔴 PRUNE: already exceeded (if all positive)

    subsetSum(a, i+1, curr+a[i], target, remaining-a[i]); // include
    subsetSum(a, i+1, curr,      target, remaining-a[i]); // exclude
}
// Pre-sort + compute suffix sums for remaining for tighter pruning
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Recursion and Backtracking/Exercises/09_Pruning.cpp`

```cpp file="Recursion and Backtracking/Exercises/09_Pruning.cpp"
```

### 10. Meet in the Middle 🔥

**Theory:** For problems where brute force is O(2ⁿ) and DP doesn't apply (e.g. n=40), split into two halves of n/2 elements. Enumerate all 2^(n/2) ≈ 2²⁰ subsets of each half independently, combine results. Total = O(2^(n/2) × log(2^(n/2))) = O(n × 2^(n/2)) — far better than O(2ⁿ).

```cpp
// Subset sum: find subset summing to target, n=40
// Split into left half [0,n/2) and right half [n/2,n)
vector<long long> leftSums, rightSums;
// enumerate all 2^20 subsets of each half, store sums
for(int mask=0; mask<(1<<(n/2)); mask++) {
    long long s=0;
    for(int i=0;i<n/2;i++) if(mask>>i&1) s+=a[i];
    leftSums.push_back(s);
}
// similarly for right half
sort(rightSums.begin(), rightSums.end());
for(long long ls : leftSums) {
    long long need = target - ls;
    if(binary_search(rightSums.begin(), rightSums.end(), need)) { /* found! */ }
}
```

> 🔥 Classic problems: Subset sum (n=40), 4-sum, partition into equal subsets with large n.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Recursion and Backtracking/Exercises/10_MeetInTheMiddle.cpp`

```cpp file="Recursion and Backtracking/Exercises/10_MeetInTheMiddle.cpp"
```

#### 🎤 Interview Q&A

**❓ When do you use meet in the middle?**

When N is around 30 to 45, too big for 2^N but small enough for 2^(N/2). Split the items in two halves, list all 2^(N/2) results of each half, sort one list and look up the matching partner with binary search or two pointers. For subset sum with N = 40 this means about one million sums per half, not 10^12. The cost is O(2^(N/2)·N) time and O(2^(N/2)) memory. It works when results from both halves can be combined with a simple test such as a sum or an XOR.

### 11. Bitmask Backtracking

**Theory:** Use an integer bitmask to track state (which elements are used/visited) instead of a boolean array. Faster due to cache efficiency and bitwise operations. O(1) state update/restore vs O(n) array operations. Essential for assignment problems, TSP-style backtracking.

```cpp
// Generate permutations using bitmask to track used elements
void permBitmask(vector<int>& a, int n, int usedMask, vector<int>& cur, vector<vector<int>>& res) {
    if(usedMask == (1<<n)-1) { res.push_back(cur); return; }
    for(int i=0;i<n;i++) {
        if(usedMask >> i & 1) continue;       // already used
        cur.push_back(a[i]);
        permBitmask(a, n, usedMask|(1<<i), cur, res); // mark used
        cur.pop_back();                         // backtrack (bitmask auto-restored since passed by value)
    }
}
```

> 💡 When bitmask is passed by value, no explicit undo needed — each recursive call gets a copy. When passed by reference, XOR to restore: mask ^= (1<<i).

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Recursion and Backtracking/Exercises/11_BitmaskBacktracking.cpp`

```cpp file="Recursion and Backtracking/Exercises/11_BitmaskBacktracking.cpp"
```

### 12. Dancing Links (DLX) 🔥

**Theory:** Knuth's Algorithm X with Dancing Links data structure for solving Exact Cover problems. Exact cover: given a matrix of 0s and 1s, select rows such that each column has exactly one 1. Covers: Sudoku, N-Queens, Pentomino tiling, Scheduling.

**Dancing Links:** Doubly circular linked list for each row and column. "Covering" a column means unlinking it — O(1) and perfectly reversible (hence "dancing"). Much faster than matrix backtracking.

```text
Core operations:
- cover(col): remove column and all rows that have a 1 in it
- uncover(col): restore in reverse order (crucial!)
- Search: pick column with min 1s, try each row, cover, recurse, uncover
```

```cpp
// Column node: L, R, U, D, S (size), C (column header)
// Row node:    L, R, U, D, C (column it belongs to)
void cover(int c) {
    // unlink column c from header list
    L[R[c]]=L[c]; R[L[c]]=R[c];
    // for each row in column c, unlink that row from all other columns
    for(int i=D[c];i!=c;i=D[i])
        for(int j=R[i];j!=i;j=R[j])
            { U[D[j]]=U[j]; D[U[j]]=D[j]; S[C[j]]--; }
}
void uncover(int c) { /* exact reverse of cover */ }
void search(int k) {
    if(R[head]==head) { /* solution found */ return; }
    int c = chooseMinCol();
    cover(c);
    for(int r=D[c];r!=c;r=D[r]) {
        for(int j=R[r];j!=r;j=R[j]) cover(C[j]);
        search(k+1);
        for(int j=L[r];j!=r;j=L[j]) uncover(C[j]);
    }
    uncover(c);
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Recursion and Backtracking/Exercises/12_DancingLinks_DLX.cpp`

```cpp file="Recursion and Backtracking/Exercises/12_DancingLinks_DLX.cpp"
```

### 13. IDDFS (Iterative Deepening DFS)

**Theory:** Run DFS with a depth limit, increasing the limit by 1 each time until goal found. Combines:

- ✅ BFS's completeness (finds solution if it exists) and optimality (finds shallowest solution first)
- ✅ DFS's O(bd) space efficiency (just the current path stack)

Each node is revisited multiple times but at exponential branching, this overhead is just a constant factor.

```cpp
bool dls(int node, int target, int depth, vector<int>& adj[]) {
    if(node == target) return true;
    if(depth == 0) return false;     // depth limit hit
    for(int v : adj[node])
        if(dls(v, target, depth-1, adj)) return true;
    return false;
}
bool iddfs(int src, int target, int maxDepth, vector<int>& adj[]) {
    for(int d = 0; d <= maxDepth; d++)
        if(dls(src, target, d, adj)) return true;
    return false;
}
```

> 🧠 At depth d, nodes visited = b⁰+b¹+...+bᵈ = O(bᵈ). The repeated work from previous iterations is only O(bᵈ⁻¹) = O(bᵈ/b) — just 1/b extra. Negligible!

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Recursion and Backtracking/Exercises/13_IDDFS.cpp`

```cpp file="Recursion and Backtracking/Exercises/13_IDDFS.cpp"
```

#### 🎤 Interview Q&A

**❓ Why is iterative deepening not wasteful although it repeats work?**

In a tree with branching factor b, the last level holds most of the nodes. Levels above it are visited again in every round, but together they add only a factor of about b/(b−1), so roughly 11% for b = 10. In exchange we get the best of both methods: the shortest solution like BFS and only O(depth) memory like DFS. It is a good choice when the depth of the solution is small and unknown and BFS would run out of memory.

### 14. Alpha-Beta Pruning 🔥

**Theory:** Optimization of Minimax algorithm for 2-player zero-sum games. Minimax explores entire game tree — exponential. Alpha-Beta prunes branches that can't affect the final decision:

- α = best score maximizer is guaranteed (lower bound)
- β = best score minimizer is guaranteed (upper bound)
- If α ≥ β: prune — current branch is irrelevant

Best case reduces O(bᵈ) to O(b^(d/2)) — same quality, square root of nodes!

```cpp
int alphaBeta(int depth, int alpha, int beta, bool isMax, /* board state */) {
    if(depth == 0) return evaluate(); // static evaluation
    if(isMax) {
        int best = INT_MIN;
        for(auto& move : getMoves()) {
            makeMove(move);
            best = max(best, alphaBeta(depth-1, alpha, beta, false));
            undoMove(move);
            alpha = max(alpha, best);
            if(beta <= alpha) break; // 🔴 BETA CUT-OFF: minimizer won't allow this
        }
        return best;
    } else {
        int best = INT_MAX;
        for(auto& move : getMoves()) {
            makeMove(move);
            best = min(best, alphaBeta(depth-1, alpha, beta, true));
            undoMove(move);
            beta = min(beta, best);
            if(beta <= alpha) break; // 🔴 ALPHA CUT-OFF: maximizer won't allow this
        }
        return best;
    }
}
// Initial call: alphaBeta(depth, INT_MIN, INT_MAX, true)
```

> 💡 Move ordering matters hugely — checking best moves first maximizes pruning. With perfect ordering → O(b^(d/2)).

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Recursion and Backtracking/Exercises/14_AlphaBetaPruning.cpp`

```cpp file="Recursion and Backtracking/Exercises/14_AlphaBetaPruning.cpp"
```

#### 🎤 Interview Q&A

**❓ Explain alpha-beta pruning and why move ordering matters.**

Minimax looks at every position. Alpha is the best score the maximising player can already force, beta the best for the minimising player. When alpha becomes greater than or equal to beta, the opponent will never allow this position, so the remaining moves can be skipped without changing the result. With perfect ordering, best moves first, only about b^(d/2) positions are visited, so the search goes twice as deep in the same time. With the worst order nothing is pruned and it is still b^d.

### 15. Memoization

**Theory:** Store results of recursive calls in a table (memo). Before computing, check if result already exists — if yes, return it immediately. Converts exponential recursive solutions into polynomial DP. Top-down DP = recursion + memoization.

**Fibonacci with memo:**

```cpp
unordered_map<int,long long> memo;
long long fib(int n) {
    if(n <= 1) return n;
    if(memo.count(n)) return memo[n]; // cache hit
    return memo[n] = fib(n-1) + fib(n-2); // cache miss: compute and store
}
```

2D memo (grid paths):

```cpp
int dp[MAXN][MAXN];
memset(dp, -1, sizeof(dp));
int paths(int r, int c) {
    if(r==0 && c==0) return 1;
    if(r<0 || c<0) return 0;
    if(dp[r][c] != -1) return dp[r][c]; // cache hit
    return dp[r][c] = paths(r-1,c) + paths(r,c-1);
}
```

> 🧠 Memoization vs Tabulation:

- Memo (top-down): Only computes needed states, natural recursion, easier to write
- Tabulation (bottom-up): No recursion overhead, better cache, harder to identify order

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Recursion and Backtracking/Exercises/15_Memoization.cpp`

```cpp file="Recursion and Backtracking/Exercises/15_Memoization.cpp"
```

## ⚡ Cheat Sheet — Master Reference Table

| Topic | Core Idea | Complexity |
|---|---|---|
| Factorial/Fibonacci | Base case + recursive step | O(n) / O(2ⁿ) naive |
| Tail Recursion | Last op is recursive call → O(1) stack | O(n) time, O(1) space |
| Master Theorem | T(n)=aT(n/b)+f(n) → 3 cases | Analysis tool |
| Recursion Tree | Visualize branching × depth | Analysis tool |
| N-Queens | Row by row + safety check + backtrack | O(n!) |
| Sudoku | Empty cell → try 1-9 → backtrack | O(9^(empty cells)) |
| Rat in Maze | Mark visited → explore → unmark | O(4^(n²)) |
| Subsets | Include/exclude each element | O(2ⁿ) |
| Permutations | Swap + recurse + swap back | O(n!) |
| Pruning | Cut branches early on constraint fail | Problem- dependent |
| Meet in Middle | Split n→n/2, solve each half | O(n × 2^(n/2)) |
| Bitmask Backtrack | Bitmask as O(1) visited array | O(n × 2ⁿ) for perms |
| DLX | Circular linked list exact cover | O(c^(cover size)) |
| IDDFS | DFS with increasing depth limits | O(bᵈ) time, O(d) space |
| Alpha-Beta | Prune minimax with α,β bounds | O(b^(d/2)) best case |
| Memoization | Cache recursive results | Reduces exp → poly |

## ⚡ Backtracking Template

Every backtracking problem follows this skeleton:

```cpp
void backtrack(state, choices) {
    if(isGoal(state)) {
        recordSolution();
        return;
    }
    for(choice : availableChoices) {
        if(!isValid(state, choice)) continue; // constraint check
        if(shouldPrune(state, choice)) continue; // pruning

        applyChoice(state, choice);    // ➡ make move
        backtrack(state, choices);     // 🔁 recurse
        undoChoice(state, choice);     // ⬅ backtrack (RESTORE)
    }
}
```

> 🔑 The undo step is non-negotiable — state after backtrack must be byte-for-byte identical to state before the choice was made.

