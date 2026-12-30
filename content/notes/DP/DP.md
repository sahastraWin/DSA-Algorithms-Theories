# 📘 Dynamic Programming — Complete Theory

> 🎯 After these notes you can recognise a DP problem from its wording, design the state, transition, base case and fill order for every classic family, prove the complexity, choose the right optimisation, and explain all of it out loud in an interview.

> 💡 These notes combine the original DP theory notes with the DP Master Guide and the ten topic guides (Trees, Graphs, Bitmask, Greedy, Partition, Strings, Tiling, Segment/Fenwick, Digit, Multidimensional). Runnable programs for every problem are in **DP-Algorithms**. ➕ marks additions, ⚠️ marks corrections.

## 🗺️ Roadmap

```mermaid
flowchart TD
  A["1. Foundations"] --> B["2. Linear, Grid, Knapsack"]
  B --> C["3. Strings, Interval / Partition"]
  C --> D["4. Tree, Graph / DAG"]
  C --> E["5. Bitmask, Tiling, Digit"]
  D --> F["6. Multidimensional, Greedy, Data structures"]
  E --> F
  F --> G["7. Optimisations: CHT, D&C, Knuth, matrices"]
```

```text
Linear → Grid → Knapsack → Interval → Tree → Bitmask → Digit → DAG → Prefix Opt → DS Opt → Advanced CF
```

## 🧠 Foundations — What DP Is and How to Think

### 🧠 What IS Dynamic Programming, Really?

Dynamic Programming is not a data structure and not an algorithm — it is a problem-solving paradigm. It is the art of breaking a problem into overlapping subproblems, solving each subproblem exactly once, and building the final answer from stored results.

**The single most important idea:** if the same subproblem appears multiple times in a recursion tree, compute it once and remember it forever.

> 💡 The name "Dynamic Programming" was coined by Richard Bellman in the 1950s — deliberately chosen to sound impressive and avoid the word "mathematical" so the US Department of Defense would fund it. It has nothing to do with "dynamic" in the programming sense.

Two ingredients every DP problem must have:

1. Optimal Substructure — the optimal solution to the problem contains optimal solutions to its subproblems
2. Overlapping Subproblems — the same subproblems are solved repeatedly in a naive recursive approach

If both are present → DP applies. If only optimal substructure → Greedy might work. If no overlapping subproblems → Divide and Conquer.

### 🔢 The Two Styles — Top-Down vs Bottom-Up

#### 🔵 Top-Down (Memoisation)

Write the natural recursion. Add a cache. Done.

```cpp
// Fibonacci — Top Down
unordered_map<int, long long> memo;

long long fib(int n) {
    if (n <= 1) return n;
    if (memo.count(n)) return memo[n];     // cache hit
    return memo[n] = fib(n - 1) + fib(n - 2); // cache miss → compute and store
}
```

**Pros:** Only computes subproblems that are actually needed. Natural to write — just recursion + cache. Easy to reason about correctness.

**Cons:** Recursive call stack overhead. Risk of stack overflow for large n. Hash map overhead if not using arrays.

#### 🔵 Bottom-Up (Tabulation)

Fill a table iteratively in the correct dependency order — smaller subproblems first.

```cpp
// Fibonacci — Bottom Up
long long fib(int n) {
    if (n <= 1) return n;
    vector<long long> dp(n + 1);
    dp[0] = 0; dp[1] = 1;
    for (int i = 2; i <= n; i++)
        dp[i] = dp[i - 1] + dp[i - 2];
    return dp[n];
}
```

**Pros:** No recursion overhead. No stack overflow. Often faster by constant factor. Cache-friendly (sequential memory access).

**Cons:** Must compute ALL subproblems (even unused ones). Figuring out the correct fill order requires understanding dependencies.

#### 🔵 Space Optimised Bottom-Up

When dp[i] only depends on a fixed number of previous states, keep only those:

```cpp
// Fibonacci — O(1) space
long long fib(int n) {
    if (n <= 1) return n;
    long long prev2 = 0, prev1 = 1;
    for (int i = 2; i <= n; i++) {
        long long curr = prev1 + prev2;
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}
```

➕ The same subproblem is solved many times in plain recursion. This is what memoisation removes:

```mermaid
flowchart TD
  A["f(5)"] --> B["f(4)"]
  A --> C["f(3) again"]
  B --> D["f(3)"]
  B --> E["f(2) again"]
  D --> F["f(2)"]
  D --> G["f(1)"]
  C -.-> H["read from memo in O(1)"]
  E -.-> H
```

> 📁 Runnable file: `DSA Patterns/DP/Theory/01_Fibonacci_Three_Styles.cpp`

### 🏗️ The 5-Step Framework to Solve ANY DP Problem

Every DP problem can be attacked with this systematic process:

```text
Step 1 — Define the state
         What does dp[i] (or dp[i][j] etc.) represent?
         The state must fully describe a subproblem.

Step 2 — Write the recurrence
         How does dp[i] relate to smaller subproblems?
         This is the mathematical heart of the solution.

Step 3 — Identify base cases
         What are the smallest subproblems with known answers?

Step 4 — Determine fill order
         Which subproblems must be solved before others?
         (For top-down: recursion handles this automatically)

Step 5 — Extract the final answer
         Is it dp[n]? max over all dp[i]? Something else?
```

> 🔑 Step 1 is the hardest and most important. A wrong state definition makes everything else fall apart. A good state definition makes the recurrence obvious.

### 🏁 The Four Questions (Golden Rule)

- 🎯 What is the state? (what do I need to remember?)
- 🔗 What is the transition? (how do states connect?)
- 🧱 What is the base case?
- 📍 Where is the answer? (dp[n-1], max(dp), dp[mask][\*], …)

### 🎤 Interview Q&A

**Q1. What is dynamic programming, and when can you use it?**
Dynamic programming solves a problem by breaking it into smaller subproblems, solving each one once and storing the result. It needs two properties. The first is optimal substructure: the best answer to the whole problem can be built from best answers to its parts. The second is overlapping subproblems: the same part appears many times, so storing it saves work. If subproblems do not overlap, like the two halves in merge sort, it is just divide and conquer and a table gives no benefit. If optimal substructure fails, as with the longest simple path in a graph with cycles, the recurrence gives wrong answers unless you add more information to the state.

**Q2. Top-down or bottom-up: which one do you choose and why?**
Both have the same time complexity because both compute each state once. I start with top-down when the transition is easier to write as recursion, or when only a small part of the states is reachable, because memoisation visits only those. I switch to bottom-up when the recursion could be about 10^5 levels deep and overflow the stack, or when I want to save memory, because a fixed fill order lets me keep only the last row or the last two values. Bottom-up also has lower constant cost, since there are no function calls. In an interview I usually explain the recurrence with recursion first and then convert it to a table.

**Q3. How do you work out the time complexity of a DP?**
Multiply the number of states by the work done per state. LCS has N×M states with O(1) work each, so it is O(NM). Matrix chain has about N²/2 intervals and tries up to N split points, so it is O(N³). TSP has 2^N·N states and N transitions each, so it is O(2^N·N²). Memory is the number of states you must keep at the same time, which may be smaller than the total if older layers can be dropped. I then compare with the limit of roughly 10^8 simple operations per second to decide if an optimisation is needed.

## 🔢 Linear DP

#### 💡 Intuition

You have a single array or string, and the answer at position i depends only on earlier positions. The dependency runs left → right, so you build the answer one element at a time.

#### 👀 When to Recognize It

- ✅ Single array/string input
- ✅ “Minimum/maximum cost to reach index i”
- ✅ “Number of ways to reach position i”
- ✅ Each state depends on O(1) or O(k) previous states

#### 🧩 Recurrence Template

```text
dp[i] = f(dp[i-1], dp[i-2], ..., dp[i-k], arr[i])
```

### 🔢 Climbing Stairs / Coin Change Variations

**Problem:** Count ways to reach step n, taking 1 or 2 steps at a time.

```text
State:      dp[i] = number of ways to reach step i
Recurrence: dp[i] = dp[i-1] + dp[i-2]
Base cases: dp[0] = 1 (standing at ground = 1 way), dp[1] = 1
```

```cpp
int climbStairs(int n) {
    if (n <= 1) return 1;
    vector<int> dp(n + 1);
    dp[0] = 1; dp[1] = 1;
    for (int i = 2; i <= n; i++)
        dp[i] = dp[i - 1] + dp[i - 2];
    return dp[n];
}
```

Generalisation — k steps allowed:

```cpp
int climbStairsK(int n, vector<int>& steps) {
    vector<long long> dp(n + 1, 0);
    dp[0] = 1;
    for (int i = 1; i <= n; i++)
        for (int s : steps)
            if (i - s >= 0)
                dp[i] += dp[i - s];
    return dp[n];
}
```

> 📁 Runnable file: `DSA Patterns/DP/Theory/02_Climbing_Stairs.cpp`

### 🔢 House Robber

**Problem:** Given array of house values, can't rob adjacent houses. Maximise loot.

```text
State:      dp[i] = max loot from houses 0..i
Recurrence: dp[i] = max(dp[i-1], dp[i-2] + arr[i])
            (skip house i) vs (rob house i + best from i-2)
Base cases: dp[0] = arr[0], dp[1] = max(arr[0], arr[1])
```

```cpp
int rob(vector<int>& arr) {
    int n = arr.size();
    if (n == 1) return arr[0];
    vector<int> dp(n);
    dp[0] = arr[0];
    dp[1] = max(arr[0], arr[1]);
    for (int i = 2; i < n; i++)
        dp[i] = max(dp[i - 1], dp[i - 2] + arr[i]);
    return dp[n - 1];
}
```

**Space optimised:**

```cpp
int rob(vector<int>& arr) {
    int prev2 = 0, prev1 = 0;
    for (int x : arr) {
        int curr = max(prev1, prev2 + x);
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}
```

> 📁 Runnable file: `DSA Patterns/DP/Theory/03_House_Robber.cpp`

### 🔢 Maximum Subarray — Kadane's Algorithm

**Problem:** Find contiguous subarray with maximum sum.

```text
State:      dp[i] = max subarray sum ending exactly at index i
Recurrence: dp[i] = max(arr[i], dp[i-1] + arr[i])
            (start fresh at i) vs (extend previous subarray)
Answer:     max over all dp[i]
```

```cpp
int maxSubarray(vector<int>& arr) {
    int currMax = arr[0], globalMax = arr[0];
    for (int i = 1; i < (int)arr.size(); i++) {
        currMax = max(arr[i], currMax + arr[i]);
        globalMax = max(globalMax, currMax);
    }
    return globalMax;
}
```

> 🔑 Kadane's is O(n) time, O(1) space — one of the most elegant DPs. The recurrence captures: "does it help to extend the previous subarray, or should I start fresh?"

> 📁 Runnable file: `DSA Patterns/DP/Theory/04_Kadane.cpp`

### 🔢 Longest Increasing Subsequence (LIS)

**Problem:** Find length of longest strictly increasing subsequence.

```text
State:      dp[i] = length of LIS ending at index i
Recurrence: dp[i] = 1 + max(dp[j]) for all j < i where arr[j] < arr[i]
Base cases: dp[i] = 1 for all i (each element alone is LIS of length 1)
Answer:     max over all dp[i]
```

```cpp
// O(n^2) DP
int lisN2(vector<int>& arr) {
    int n = arr.size();
    vector<int> dp(n, 1);
    int ans = 1;
    for (int i = 1; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (arr[j] < arr[i])
                dp[i] = max(dp[i], dp[j] + 1);
        }
        ans = max(ans, dp[i]);
    }
    return ans;
}
```

O(n log n) LIS using patience sorting + binary search:

```cpp
int lisNLogN(vector<int>& arr) {
    vector<int> tails;  // tails[i] = smallest tail of all IS of length i+1
    for (int x : arr) {
        // Find first tail >= x (lower_bound for strictly increasing)
        auto it = lower_bound(tails.begin(), tails.end(), x);
        if (it == tails.end())
            tails.push_back(x);  // extend LIS
        else
            *it = x;             // replace to keep tails minimal
    }
    return tails.size();
}
```

> 🔑 tails is always sorted. lower\_bound finds where to place x. The size of tails is always the LIS length. The actual tails array is NOT the LIS itself — only its length is correct.

| ❌ Mistake | ✅ Fix |
|---|---|
| Wrong base case (starting at i=1 when i=0 is needed) | Always define dp[0], dp[1] explicitly |
| Off-by-one in loop bounds | Draw the dependency arrow first |
| Forgetting the “do nothing” transition | Include dp[i] = dp[i-1] if skipping is valid |
| Taking the answer at the wrong place | The answer is often max over ALL dp[i], not just dp[n-1] |

> 📁 Runnable file: `DSA Patterns/DP/Theory/05_LIS.cpp`

### 🎤 Interview Q&A

**Q1. In House Robber, why is it enough to remember only two values?**
The state dp[i] is the best total using the first i houses. For house i there are two choices: skip it, which gives dp[i-1], or rob it, which forces house i-1 to be skipped and gives dp[i-2] + nums[i]. The recurrence never looks further back than two positions, so an array is not needed and two rolling variables hold everything. This turns O(N) memory into O(1) while the time stays O(N). For the circular version I run the same function twice, once without the first house and once without the last, because those two cannot both be robbed.

**Q2. Explain the O(N log N) solution for LIS. Is the tails array the actual subsequence?**
tails[k] stores the smallest possible last value of an increasing subsequence of length k+1. A smaller tail is always at least as good, because more future values can extend it. For each number I binary search the first tail that is not smaller and replace it, or append when the number is larger than all tails. The length of the array is the LIS length. The array itself is usually not a real subsequence, since values are overwritten by later elements. To print the sequence I also store, for each element, its position in tails and the index of its predecessor, and then walk back. For a non-decreasing subsequence I use upper_bound in place of lower_bound.

**Q3. Why does Kadane's algorithm count as DP?**
Its state is the maximum sum of a subarray that ends exactly at index i. That is max(a[i], best ending at i-1 plus a[i]), which is a normal recurrence with one previous state. The final answer is the maximum over all i, because the best subarray may end anywhere. The common mistake is starting the answer at 0, which fails when all numbers are negative; start it at the first element.

## 🟨 Grid DP

#### 💡 Intuition

You move on a 2D grid in restricted directions, usually right and down. The state is (row, col) and the answer depends on neighbouring cells.

#### 👀 When to Recognize It

- ✅ “Robot on a grid”
- ✅ “Count paths from top-left to bottom-right”
- ✅ “Minimum cost path”
- ✅ Obstacles, special cells, or direction constraints

```text
dp[r][c] = f(dp[r-1][c], dp[r][c-1], grid[r][c])
Base: dp[0][0] = grid[0][0]
      dp[0][c] = dp[0][c-1] + grid[0][c]   // top row
      dp[r][0] = dp[r-1][0] + grid[r][0]   // left column
```

### 🔢 Unique Paths

**Problem:** Count paths from top-left to bottom-right of m×n grid, moving only right or down.

```text
State:      dp[i][j] = number of paths to reach cell (i, j)
Recurrence: dp[i][j] = dp[i-1][j] + dp[i][j-1]
Base:       dp[0][j] = dp[i][0] = 1 (only one way along edges)
```

```cpp
int uniquePaths(int m, int n) {
    vector<vector<long long>> dp(m, vector<long long>(n, 1));
    for (int i = 1; i < m; i++)
        for (int j = 1; j < n; j++)
            dp[i][j] = dp[i - 1][j] + dp[i][j - 1];
    return dp[m - 1][n - 1];
}
```

> 🔑 This is also C(m+n-2, m-1) — a direct combinatorics formula. Both approaches work.

> 📁 Runnable file: `DSA Patterns/DP/Theory/24_Unique_Paths.cpp`

### 🔢 Minimum Path Sum in Grid

```text
State:      dp[i][j] = min cost to reach (i, j) from (0, 0)
Recurrence: dp[i][j] = grid[i][j] + min(dp[i-1][j], dp[i][j-1])
Base:       dp[0][0] = grid[0][0]
            dp[0][j] = dp[0][j-1] + grid[0][j]  (only from left)
            dp[i][0] = dp[i-1][0] + grid[i][0]  (only from above)
```

```cpp
int minPathSum(vector<vector<int>>& grid) {
    int m = grid.size(), n = grid[0].size();
    vector<vector<int>> dp(m, vector<int>(n, 0));
    dp[0][0] = grid[0][0];
    for (int j = 1; j < n; j++) dp[0][j] = dp[0][j-1] + grid[0][j];
    for (int i = 1; i < m; i++) dp[i][0] = dp[i-1][0] + grid[i][0];
    for (int i = 1; i < m; i++)
        for (int j = 1; j < n; j++)
            dp[i][j] = grid[i][j] + min(dp[i-1][j], dp[i][j-1]);
    return dp[m-1][n-1];
}
```

> 📁 Runnable file: `DSA Patterns/DP/Theory/25_Min_Path_Sum.cpp`

### 🎤 Interview Q&A

**Q1. Why can grid DP use a single row, and why does the update direction matter?**
With moves right and down, dp[r][c] depends only on the cell above and the cell to the left. If I scan left to right with one array, dp[c] still holds the value from the row above before I overwrite it, and dp[c-1] already holds the value of the current row. Both needed values are present, so O(cols) memory is enough. If the recurrence also needs the diagonal cell, as in Maximal Square or LCS, I save the old dp[c] in one extra variable before overwriting it.

**Q2. When does this DP stop working on a grid?**
It works because the allowed moves never return to an earlier cell, so row-major order is a valid order of dependencies. If all four directions are allowed there are cycles and there is no such order. Then a minimum cost path is a shortest-path problem: BFS for equal costs, 0-1 BFS for costs 0 and 1, and Dijkstra for non-negative costs. If moves must go to strictly larger values, as in Longest Increasing Path in a Matrix, there are again no cycles and memoised DFS works in O(rows × cols).

**Q3. Why is Dungeon Game solved from the bottom-right corner?**
The question asks for the minimum starting health, which depends on what happens later on the path and not on what was collected so far. From the start, two partial paths cannot be compared, because one may have more current health and the other a better worst point. Backwards, the state is clean: need[r][c] is the minimum health required on entering the cell, equal to max(1, min(need of right, need of down) - value). The lesson is to pick the direction in which a single number describes the future completely.

## 🎒 Knapsack DP

#### 💡 Intuition

You have items with weights and values, and a capacity limit. Choose items to maximize or minimize something.

### 🎒 The 4 Knapsack Variants

| Variant | Each item used | Constraint |
|---|---|---|
| 0/1 Knapsack | At most once | Capacity W |
| Unbounded Knapsack | Unlimited times | Capacity W |
| Bounded Knapsack | At most cnt[i] times | Capacity W |
| Grouped Knapsack | At most 1 from each group | Capacity W |

### 🔢 0/1 Knapsack

**Problem:** n items with weights and values. Knapsack capacity W. Maximise value without exceeding W. Each item used at most once.

```text
State:      dp[i][w] = max value using items 0..i-1 with capacity w
Recurrence: dp[i][w] = max(dp[i-1][w],              ← skip item i-1
                           dp[i-1][w - wt[i-1]] + val[i-1])  ← take item i-1 (if w >= wt[i-1])
Base cases: dp[0][w] = 0 for all w (no items → 0 value)
```

```cpp
int knapsack01(vector<int>& wt, vector<int>& val, int W) {
    int n = wt.size();
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));

    for (int i = 1; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            dp[i][w] = dp[i - 1][w];  // skip item i
            if (w >= wt[i - 1])
                dp[i][w] = max(dp[i][w], dp[i - 1][w - wt[i - 1]] + val[i - 1]);
        }
    }
    return dp[n][W];
}
```

Space optimised to O(W) — iterate w in reverse:

```cpp
int knapsack01Opt(vector<int>& wt, vector<int>& val, int W) {
    int n = wt.size();
    vector<int> dp(W + 1, 0);

    for (int i = 0; i < n; i++) {
        // Reverse iteration prevents using item i twice
        for (int w = W; w >= wt[i]; w--)
            dp[w] = max(dp[w], dp[w - wt[i]] + val[i]);
    }
    return dp[W];
}
```

> ⚠️ Why reverse? In 0/1 knapsack, each item is used at most once. If you iterate w forward, dp[w - wt[i]] might already include item i from the current iteration (using it twice). Reverse ensures dp[w - wt[i]] still refers to the state before item i was considered.

> 📁 Runnable file: `DSA Patterns/DP/Theory/06_Knapsack_01.cpp`

### 🔢 Unbounded Knapsack

**Problem:** Same as 0/1 but each item can be used unlimited times.

```text
Recurrence: dp[w] = max(dp[w], dp[w - wt[i]] + val[i])
```

**Only change:** iterate w FORWARD — allows using the same item again.

```cpp
int knapsackUnbounded(vector<int>& wt, vector<int>& val, int W) {
    vector<int> dp(W + 1, 0);
    for (int i = 0; i < (int)wt.size(); i++)
        for (int w = wt[i]; w <= W; w++)   // forward ← key difference
            dp[w] = max(dp[w], dp[w - wt[i]] + val[i]);
    return dp[W];
}
```

> 📁 Runnable file: `DSA Patterns/DP/Theory/07_Knapsack_Unbounded.cpp`

### 🔢 Coin Change — Minimum Coins

**Problem:** Minimum number of coins to make amount. Unlimited supply of each coin.

```text
State:      dp[w] = min coins to make amount w
Recurrence: dp[w] = 1 + min(dp[w - coin]) for each coin <= w
Base cases: dp[0] = 0, dp[w] = INF initially
```

```cpp
int coinChange(vector<int>& coins, int amount) {
    vector<int> dp(amount + 1, INT_MAX);
    dp[0] = 0;
    for (int w = 1; w <= amount; w++) {
        for (int c : coins) {
            if (c <= w && dp[w - c] != INT_MAX)
                dp[w] = min(dp[w], dp[w - c] + 1);
        }
    }
    return dp[amount] == INT_MAX ? -1 : dp[amount];
}
```

> 📁 Runnable file: `DSA Patterns/DP/Theory/08_Coin_Change_Minimum.cpp`

### 🔢 Coin Change — Count Ways

**Problem:** Count number of ways to make amount. Unbounded coins.

```text
State:      dp[w] = number of ways to make amount w
Recurrence: dp[w] += dp[w - coin]  for each coin <= w
Base cases: dp[0] = 1 (one way to make 0 — use no coins)
```

```cpp
long long coinChangeWays(vector<int>& coins, int amount) {
    vector<long long> dp(amount + 1, 0);
    dp[0] = 1;
    // Iterate coins in outer loop → counts combinations (not permutations)
    for (int c : coins)
        for (int w = c; w <= amount; w++)
            dp[w] += dp[w - c];
    return dp[amount];
}
```

> 🔑 Combinations vs Permutations: If coins are in the outer loop and amounts in the inner loop → counts unordered combinations (coin change). If amounts in the outer loop and coins in the inner loop → counts ordered permutations (climbing stairs with k steps).

➕ The direction of the inner loop decides whether an item can be reused:

```mermaid
flowchart LR
  A["Process item i"] --> B{"Can it be reused?"}
  B -->|"No: 0/1"| C["w from W down to weight"]
  B -->|"Yes: unbounded"| D["w from weight up to W"]
  C --> E["dp[w - weight] is still the old row"]
  D --> F["dp[w - weight] may already contain item i"]
```

| ❌ Mistake | ✅ Fix |
|---|---|
| Forward vs reverse confusion | Reverse = 0/1, Forward = unbounded |
| Off-by-one in item indexing | 1-indexed items in 2D DP, 0-indexed capacity |
| Missing weight[i] <= w guard | Always check before reading dp[w - weight[i]] |
| Not checking total % 2 | Check feasibility first in partition problems |

> 📁 Runnable file: `DSA Patterns/DP/Theory/09_Coin_Change_Ways.cpp`

### 🎤 Interview Q&A

**Q1. In the one-dimensional 0/1 knapsack, why must the capacity loop run backwards?**
The two-dimensional recurrence reads dp[i-1][w - weight], a value from before item i was considered. In one array, going from W down to weight guarantees that dp[w - weight] has not been updated for this item yet, so it still means "without item i". If I go forwards, dp[w - weight] may already include item i, and adding it again uses the item twice. That is wrong for 0/1 but exactly what the unbounded version needs, so the only difference between the two programs is the loop direction.

**Q2. Coin Change II counts combinations. What happens if you swap the two loops?**
With coins in the outer loop, all uses of coin 1 are decided before coin 2 is considered, so every combination is built in one fixed order and counted once. With the amount in the outer loop, each amount tries every coin as the last coin, so 1+2 and 2+1 are counted separately and the result is the number of ordered sequences. For amount 3 with coins {1,2} the first gives 2 and the second gives 3. For the minimum number of coins the order does not matter, because a minimum is not affected by counting the same set twice.

**Q3. Knapsack runs in O(N·W). Why is it still called NP-hard?**
W is a number, and its size in the input is only log W bits. O(N·W) is polynomial in the value of W but exponential in the number of bits, which is called pseudo-polynomial time. If W is 10^4 the DP is fast; if W is 10^18 it is impossible. When W is huge but the values are small, I swap the roles and let dp[v] be the minimum weight that reaches value v. When N is at most about 40, meet in the middle gives O(2^(N/2)) times a log factor.

## 🔤 DP on Strings

### 🧠 Why strings need DP

A string problem usually compares, edits, splits or rebuilds one or two strings. Trying all subsequences costs O(2^N), and the same pair of positions is reached again and again. The number of different subproblems is small: one string gives O(N) prefixes or O(N²) intervals, and two strings give O(N·M) pairs of prefixes.

> 🔑 The state is almost always made of **indices into the strings**, never the strings themselves.

### 📊 The 5 core string DP patterns

| Pattern | State | Typical problems |
|---|---|---|
| P1 Two strings | dp[i][j] = answer for prefixes s[0..i-1] and t[0..j-1] | LCS, edit distance, SCS |
| P2 One string, interval | dp[i][j] = answer for s[i..j] | Longest palindromic subsequence, minimum insertions |
| P3 One string, prefix | dp[i] = answer for the first i characters | Word break, minimum palindrome cuts, decode ways |
| P4 Subsequence counting | dp[i][j] = number of ways prefix i contains prefix j | Distinct subsequences |
| P5 Combined / matching | dp[i][j] over string and pattern, often with a helper table | Wildcard, regex, palindrome table + cuts |

### 🔢 Longest Common Subsequence (LCS)

**Problem:** Find length of longest subsequence common to both strings.

```text
State:      dp[i][j] = LCS length of s1[0..i-1] and s2[0..j-1]
Recurrence:
  if s1[i-1] == s2[j-1]:  dp[i][j] = dp[i-1][j-1] + 1
  else:                   dp[i][j] = max(dp[i-1][j], dp[i][j-1])
Base cases: dp[i][0] = dp[0][j] = 0 (empty string → LCS = 0)
```

```cpp
int lcs(string& s1, string& s2) {
    int m = s1.size(), n = s2.size();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (s1[i - 1] == s2[j - 1])
                dp[i][j] = dp[i - 1][j - 1] + 1;
            else
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
        }
    }
    return dp[m][n];
}
```

**Space optimised to O(n):**

```cpp
int lcsOpt(string& s1, string& s2) {
    int m = s1.size(), n = s2.size();
    vector<int> prev(n + 1, 0), curr(n + 1, 0);
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (s1[i - 1] == s2[j - 1])
                curr[j] = prev[j - 1] + 1;
            else
                curr[j] = max(prev[j], curr[j - 1]);
        }
        swap(prev, curr);
    }
    return prev[n];
}
```

LCS variants — all reduce to LCS:

| Problem | Reduction |
|---|---|
| Longest Common Substring | dp[i][j] = dp[i-1][j-1]+1 only if match, else 0 |
| Shortest Common Supersequence | m + n - LCS(s1, s2) |
| Minimum Insertions to palindrome | make LCS(s, reverse(s)) → n - LCS |
| Longest Palindromic Subsequence | LCS(s, reverse(s)) |
| Edit Distance | Related but distinct recurrence |

> 📁 Runnable file: `DSA Patterns/DP/Theory/10_LCS.cpp`

### 🔢 Edit Distance (Levenshtein Distance)

**Problem:** Minimum insertions, deletions, and substitutions to convert s1 to s2.

```text
State:      dp[i][j] = edit distance between s1[0..i-1] and s2[0..j-1]
Recurrence:
  if s1[i-1] == s2[j-1]:  dp[i][j] = dp[i-1][j-1]         (no op needed)
  else: dp[i][j] = 1 + min(dp[i-1][j-1],   ← substitute
                            dp[i-1][j],     ← delete from s1
                            dp[i][j-1])     ← insert into s1
Base cases: dp[i][0] = i (delete all of s1), dp[0][j] = j (insert all of s2)
```

```cpp
int editDistance(string& s1, string& s2) {
    int m = s1.size(), n = s2.size();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

    for (int i = 0; i <= m; i++) dp[i][0] = i;
    for (int j = 0; j <= n; j++) dp[0][j] = j;

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (s1[i - 1] == s2[j - 1])
                dp[i][j] = dp[i - 1][j - 1];
            else
                dp[i][j] = 1 + min({dp[i-1][j-1], dp[i-1][j], dp[i][j-1]});
        }
    }
    return dp[m][n];
}
```

> 📁 Runnable file: `DSA Patterns/DP/Theory/11_Edit_Distance.cpp`

### 🔢 Distinct Subsequences

**Problem:** Count distinct subsequences of s1 that equal s2.

```text
State:      dp[i][j] = number of ways s2[0..j-1] appears as subsequence in s1[0..i-1]
Recurrence:
  if s1[i-1] == s2[j-1]:
      dp[i][j] = dp[i-1][j-1] + dp[i-1][j]
      (use s1[i-1] to match s2[j-1]) + (don't use s1[i-1])
  else:
      dp[i][j] = dp[i-1][j]  (can't use s1[i-1])
Base: dp[i][0] = 1 (empty s2 is always a subsequence)
      dp[0][j] = 0 for j > 0 (can't match non-empty s2 with empty s1)
```

```cpp
long long distinctSubseq(string& s1, string& s2) {
    int m = s1.size(), n = s2.size();
    vector<vector<long long>> dp(m + 1, vector<long long>(n + 1, 0));
    for (int i = 0; i <= m; i++) dp[i][0] = 1;

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            dp[i][j] = dp[i - 1][j];
            if (s1[i - 1] == s2[j - 1])
                dp[i][j] += dp[i - 1][j - 1];
        }
    }
    return dp[m][n];
}
```

> 📁 Runnable file: `DSA Patterns/DP/Theory/17_Distinct_Subsequences.cpp`

### 🔢 Wildcard Matching

**Problem:** Match string s with pattern p where ? matches any single character and \* matches any sequence (including empty).

```text
State:      dp[i][j] = can p[0..j-1] match s[0..i-1]?
Recurrence:
  p[j-1] == '?'  or  p[j-1] == s[i-1]:
      dp[i][j] = dp[i-1][j-1]
  p[j-1] == '*':
      dp[i][j] = dp[i][j-1]     ← '*' matches empty
              || dp[i-1][j]     ← '*' matches one more character of s
  else:  dp[i][j] = false
Base: dp[0][0] = true
      dp[0][j] = dp[0][j-1] && p[j-1] == '*'
```

```cpp
bool wildcardMatch(string& s, string& p) {
    int m = s.size(), n = p.size();
    vector<vector<bool>> dp(m + 1, vector<bool>(n + 1, false));
    dp[0][0] = true;
    for (int j = 1; j <= n; j++)
        dp[0][j] = dp[0][j - 1] && p[j - 1] == '*';

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (p[j - 1] == '*')
                dp[i][j] = dp[i][j - 1] || dp[i - 1][j];
            else if (p[j - 1] == '?' || p[j - 1] == s[i - 1])
                dp[i][j] = dp[i - 1][j - 1];
        }
    }
    return dp[m][n];
}
```

> 📁 Runnable file: `DSA Patterns/DP/Theory/18_Wildcard_Matching.cpp`

### 👀 How to recognise string DP

| Words in the problem | State to try |
|---|---|
| "common subsequence", "compare two strings" | dp[i][j] on two prefixes |
| "convert s to t", "insert / delete / replace" | dp[i][j] = cost for two prefixes |
| "palindrome" + subsequence, insertions or deletions | dp[i][j] = interval s[i..j] |
| "split the string into words / parts" | dp[i] = first i characters |
| "count the ways t appears in s" | dp[i][j] = count for two prefixes |
| "pattern with * or ?" | dp[i][j] = does pattern prefix j match text prefix i |

**State rule:** one string with inner structure → interval dp[i][j]; two strings → two prefixes; a string cut from left to right → prefix dp[i].

### 🔁 Problems that reduce to LCS

| Problem | Formula |
|---|---|
| Longest palindromic subsequence | LPS(s) = LCS(s, reverse(s)) |
| Minimum insertions to make s a palindrome | N − LPS(s) |
| Minimum deletions to make s a palindrome | N − LPS(s) |
| Minimum insertions + deletions to turn s into t | N + M − 2·LCS(s, t) |
| Shortest common supersequence length | N + M − LCS(s, t) |

> ⚠️ Correction: the source guide gave "N − LCS(s, t)" as the number of deletions that makes s equal to t. That counts only the deletions from s. The M − LCS(s, t) missing characters must also be inserted (or deleted from t), so the total is N + M − 2·LCS(s, t).

### ⚡ String DP reference

| Problem | State | TC | SC |
|---|---|---|---|
| LCS | dp[i][j] prefixes | O(N·M) | O(N·M), O(M) for length only |
| Edit distance | dp[i][j] prefixes | O(N·M) | O(N·M) → O(M) |
| Longest palindromic subsequence | dp[i][j] interval | O(N²) | O(N²) → O(N) |
| Longest palindromic substring | expand around centre / dp[i][j] | O(N²) | O(1) / O(N²) |
| Word break | dp[i] prefix | O(N²·L) | O(N) |
| Distinct subsequences | dp[i][j] prefixes | O(N·M) | O(N·M) → O(M) |
| Palindrome partitioning, min cuts | dp[i] + palindrome table | O(N²) | O(N²) |
| Wildcard / regex | dp[i][j] | O(N·M) | O(N·M) → O(M) |

### 🎤 Interview Q&A

**Q1. Derive the edit distance recurrence.**
Let dp[i][j] be the minimum operations to turn the first i characters of s into the first j characters of t. If the last characters are equal, nothing is needed for them and the answer is dp[i-1][j-1]. Otherwise the last operation is one of three. Deleting s[i-1] leaves dp[i-1][j], inserting t[j-1] leaves dp[i][j-1], and replacing leaves dp[i-1][j-1]; we take the minimum plus one. The base cases are dp[i][0] = i, delete everything, and dp[0][j] = j, insert everything. It costs O(NM) time, and two rows are enough if only the distance is needed.

**Q2. How do you print the LCS and not just its length?**
Keep the full table and start at dp[N][M]. If s[i-1] equals t[j-1], that character belongs to the LCS, so add it and move diagonally. Otherwise move to the neighbour with the larger value, up or left. The characters come out in reverse order, so reverse the result at the end. This takes O(N+M) extra steps but needs the O(NM) table. If memory is a problem, Hirschberg's algorithm rebuilds the sequence in O(NM) time and O(M) space with divide and conquer.

**Q3. In wildcard matching, how is `*` handled without a third loop?**
`*` can match an empty string or one more character. Matching empty gives dp[i][j-1], which ignores the star. Matching one more character gives dp[i-1][j], which consumes a text character and keeps the star available. Any longer match is a repetition of the second choice, so an OR of two cells replaces the loop over all lengths and keeps the total at O(NM). In regex matching the star belongs to the previous character, so the first option skips two pattern characters, dp[i][j-2], and the second is allowed only if the previous character matches.

## 🧩 Interval and Partition DP

#### 💡 Intuition

The problem deals with a contiguous subarray or substring. The answer for [i, j] is built from answers for smaller intervals inside it.

🧠 Mental model: “If I split [i, j] at position k, what is the cost?”

#### 👀 When to Recognize It

- ✅ “Merge elements and pay a cost”
- ✅ “Remove characters/elements from a string/array”
- ✅ “Optimal way to parenthesize”
- ✅ “Palindrome decomposition/counting”

#### 🧩 Recurrence Template

```text
dp[i][j] = min/max over all k in [i, j-1]:
               f(dp[i][k], dp[k+1][j], cost(i, j, k))
Base: dp[i][i] = base case for a single element
```

⚠️ Traversal order is critical. Fill by increasing interval length, never by i or j alone.

### 🧠 What is partition DP?

Partition DP **splits** a sequence into parts, solves the parts and combines them with a cost. You try every split point and keep the best. The cost function must be computable in O(1), often with prefix sums, or at worst O(N).

| Flavour | State and transition | Examples |
|---|---|---|
| Linear partition | dp[i] = min/max over j < i of dp[j] + cost(j+1, i) | Palindrome cuts, word break |
| Interval partition | dp[i][j] = min/max over k of dp[i][k] + dp[k+1][j] + cost(i, j) | Matrix chain, stone merging |
| Partition into K groups | dp[i][k] = min over j of max(dp[j][k-1], cost(j+1, i)) | Split array, painter's partition |

### 🧠 The core mental model

- **Linear:** dp[5] tries every position of the last cut: dp[0]+cost(1,5), dp[1]+cost(2,5), dp[2]+cost(3,5), dp[3]+cost(4,5), dp[4]+cost(5,5).
- **Interval:** dp[0][5] tries every split k: [0..0]|[1..5], [0..1]|[2..5], [0..2]|[3..5], [0..3]|[4..5], [0..4]|[5..5].

> 🔑 Always ask: **"Where is the LAST (or first) split point?"** That one question gives the whole recurrence.

### 🔢 Matrix Chain Multiplication

**Problem:** Given n matrices, find minimum scalar multiplications to compute their product. Order of multiplication matters but not which matrices — only the parenthesisation.

```text
State:      dp[i][j] = min cost to multiply matrices i through j (0-based)
Recurrence: dp[i][j] = min over all k in [i, j-1]:
                dp[i][k] + dp[k+1][j] + dims[i] * dims[k+1] * dims[j+1]
Base cases: dp[i][i] = 0 (single matrix, no multiplication needed)
Fill order: by increasing length of subchain (l = 2, 3, ..., n)
```

```cpp
int matrixChain(vector<int>& dims) {
    // dims has n+1 values: matrix i has dims dims[i] x dims[i+1]
    int n = dims.size() - 1;  // number of matrices
    vector<vector<int>> dp(n, vector<int>(n, 0));

    // l = chain length
    for (int l = 2; l <= n; l++) {
        for (int i = 0; i <= n - l; i++) {
            int j = i + l - 1;
            dp[i][j] = INT_MAX;
            for (int k = i; k < j; k++) {
                int cost = dp[i][k] + dp[k + 1][j]
                           + dims[i] * dims[k + 1] * dims[j + 1];
                dp[i][j] = min(dp[i][j], cost);
            }
        }
    }
    return dp[0][n - 1];
}
```

> 📁 Runnable file: `DSA Patterns/DP/Theory/12_Matrix_Chain.cpp`

### 🧠 The Interval DP Pattern

Interval DP solves problems on contiguous subarrays or substrings where you split a range at some point and combine results.

**General template:**

```text
State:   dp[i][j] = answer for subproblem on range [i, j]
Fill order: by increasing length (l = 1, 2, ..., n)
           for i = 0..n-l, j = i+l-1
Recurrence: dp[i][j] = min/max over split point k in [i, j-1]:
               f(dp[i][k], dp[k+1][j], cost of combining)
```

**Classic examples:**

- Matrix Chain Multiplication (above)
- Burst Balloons
- Minimum Cost to Merge Stones
- Palindrome Partitioning
- Optimal BST

### 🔢 Burst Balloons

**Problem:** Array of balloons with values. Bursting balloon i gives arr[i-1] \* arr[i] \* arr[i+1] coins. Find max coins to burst all.

**Key insight:** Think of the LAST balloon to burst in range [i, j], not the first. If k is last, its neighbours at the time of bursting are arr[i-1] and arr[j+1] (already burst).

```text
State:      dp[i][j] = max coins from bursting all balloons in (i, j) exclusively
            (i and j are boundaries, NOT burst)
Recurrence: dp[i][j] = max over k in (i, j):
               dp[i][k] + arr[i]*arr[k]*arr[j] + dp[k][j]
               (k is the LAST to burst in (i, j))
Base cases: dp[i][j] = 0 when j <= i+1 (no balloons between i and j)
```

```cpp
int maxCoins(vector<int>& arr) {
    int n = arr.size();
    // Add boundary 1s
    vector<int> nums = {1};
    for (int x : arr) nums.push_back(x);
    nums.push_back(1);

    int m = nums.size();
    vector<vector<int>> dp(m, vector<int>(m, 0));

    // l = gap between i and j (at least 2 for a balloon to exist between)
    for (int l = 2; l < m; l++) {
        for (int i = 0; i < m - l; i++) {
            int j = i + l;
            for (int k = i + 1; k < j; k++) {
                dp[i][j] = max(dp[i][j],
                    dp[i][k] + nums[i] * nums[k] * nums[j] + dp[k][j]);
            }
        }
    }
    return dp[0][m - 1];
}
```

> 📁 Runnable file: `DSA Patterns/DP/Theory/13_Burst_Balloons.cpp`

### 🔢 Palindrome Partitioning — Minimum Cuts

**Problem:** Minimum cuts to partition string s into all palindromes.

```text
State:      dp[i] = min cuts for s[0..i]
Recurrence: dp[i] = min over j in [0, i] where s[j..i] is palindrome:
               0        if j == 0 (whole thing is palindrome)
               dp[j-1] + 1  otherwise
```

```cpp
int minCuts(string& s) {
    int n = s.size();
    // Precompute palindrome check
    vector<vector<bool>> isPalin(n, vector<bool>(n, false));
    for (int i = n - 1; i >= 0; i--) {
        for (int j = i; j < n; j++) {
            if (s[i] == s[j] && (j - i <= 2 || isPalin[i + 1][j - 1]))
                isPalin[i][j] = true;
        }
    }

    vector<int> dp(n, INT_MAX);
    for (int i = 0; i < n; i++) {
        if (isPalin[0][i]) { dp[i] = 0; continue; }
        for (int j = 1; j <= i; j++) {
            if (isPalin[j][i] && dp[j - 1] != INT_MAX)
                dp[i] = min(dp[i], dp[j - 1] + 1);
        }
    }
    return dp[n - 1];
}
```

> 📁 Runnable file: `DSA Patterns/DP/Theory/14_Palindrome_Cuts.cpp`

### 📊 Fill order (critical)

Every dp[i][j] needs shorter intervals, so all intervals of length 1 are filled first, then length 2, and so on. In the table this moves diagonal by diagonal away from the main diagonal:

```text
        j=0  j=1  j=2  j=3
i=0      1    2    3    4        the number is the filling round:
i=1           1    2    3        round 1 = length 1 (main diagonal)
i=2                1    2        round 2 = length 2
i=3                     1        round 4 = the answer dp[0][n-1]
```

```cpp
/*
 * WHY fill by increasing length?
 *
 * dp[i][j] depends on dp[i][k] and dp[k+1][j]
 * Both have SMALLER length than [i..j]
 * So we must compute all shorter intervals first!
 *
 * CORRECT fill order:
 */
// Method 1: By length (most common, always correct)
for (int len = 1; len <= n; len++) {        // length of interval
    for (int i = 0; i <= n - len; i++) {    // left boundary
        int j = i + len - 1;                // right boundary
        for (int k = i; k < j; k++) {       // split point
            // dp[i][j] = f(dp[i][k], dp[k+1][j])
        }
    }
}
// Method 2: By right boundary (also correct for many problems)
for (int j = 0; j < n; j++) {
    for (int i = j; i >= 0; i--) {
        for (int k = i; k < j; k++) {
            // dp[i][j] = f(dp[i][k], dp[k+1][j])
        }
    }
}
// Method 3: Memoized recursion (easiest to code, same TC)
// function<int(int,int)> solve = [&](int i, int j) -> int {
//     if (i == j) return base_case;
//     if (memo[i][j] != -1) return memo[i][j];
//     int res = INF;
//     for (int k = i; k < j; k++)
//         res = min(res, solve(i,k) + solve(k+1,j) + cost(i,j));
//     return memo[i][j] = res;
// };
```

Common mistakes with the order: filling row by row from i = 0 (then dp[k+1][j] is not ready), forgetting to set dp[i][i], and letting k reach j when the recurrence uses dp[k+1][j] (k must stop at j-1).

### 👀 How to recognise partition DP

Trigger words: "partition / split / divide into K parts", "merge adjacent", "minimum cost to combine", "optimal order of operations", "multiply / burst / remove".

| What the problem asks | State |
|---|---|
| Split into K parts, minimise the maximum | dp[i][k] |
| Merge or remove inside a range | dp[i][j] |
| Best cut of a prefix | dp[i] |

### ⚡ Partition DP reference

| Problem | Transition cost | TC |
|---|---|---|
| Matrix chain | dims[i-1]·dims[k]·dims[j] | O(N³) |
| Burst balloons | dp[i][k] + dp[k][j] + nums[i]·nums[k]·nums[j], k is burst last | O(N³) |
| Stone merging | sum(i..j) | O(N³), O(N²) with Knuth |
| Palindrome partition | dp[i] = min(dp[j-1] + 1) if s[j..i] is a palindrome | O(N²) |
| Partition into K parts | max(dp[j][k-1], sum(j+1..i)) | O(N²·K) |
| Egg drop | dp[e][t] = dp[e-1][t-1] + dp[e][t-1] + 1 | O(E·T), T = number of trials |
| Optimal BST | sum(freq[i..j]) for root k | O(N³), O(N²) with Knuth |
| Maximise the minimum sweetness | binary search + greedy check | O(N·log S) |
| Zuma | interval + number of attached equal balls | O(N³) |

| ❌ Mistake | ✅ Fix |
|---|---|
| Looping i then j instead of by length | Outer loop = interval length |
| Wrong split range | k goes from i to j-1 (draw intervals on paper) |
| Forgetting padding (Burst Balloons style) | Check whether boundaries affect cost |
| INT\_MAX + something overflow | Use long long or check before adding |

### 🎤 Interview Q&A

**Q1. In Burst Balloons, why think about the last balloon and not the first?**
If balloon k is burst first, its neighbours become adjacent, so the left part and the right part now depend on each other and cannot be solved separately. If k is the last balloon burst between boundaries i and j, everything inside (i,k) and (k,j) is already gone, so its neighbours are exactly the boundaries. The coins are nums[i]·nums[k]·nums[j], and the two sides are independent. Choosing the last operation restores independent subproblems, and this trick works for many removal problems.

**Q2. Why fill interval DP by length?**
dp[i][j] uses dp[i][k] and dp[k+1][j], and both are strictly shorter. With length in the outer loop, every shorter interval is complete before it is needed. Iterating i from high to low and j from low to high also works, because dp[k+1][j] has a larger i and dp[i][k] has a smaller j. Iterating i from low to high fails, since rows below i are still empty. If the order is hard to see, memoised recursion finds it automatically with the same complexity.

**Q3. "Split an array into K parts and minimise the largest sum." DP or binary search?**
The DP is dp[i][k] = min over j of max(dp[j][k-1], sum(j+1..i)), which costs O(N²K) and works for any cost function. When all numbers are non-negative, a larger limit is always at least as easy to satisfy, so I can binary search the limit and greedily count how many parts it needs. That costs O(N log S) and O(1) memory. I would present the DP to show the structure and then the binary search as the better solution, and I would mention that negative numbers break the greedy check.

## 🌳 Tree DP

### 🧠 What is a tree?

Before DP on Trees, your mental model of a tree must be crystal clear.

```text
A Tree is:
- N nodes, N-1 edges
- Connected, acyclic graph
- Has a ROOT (usually node 0 or 1)
- Every node has exactly ONE parent (except root)
- DFS on tree = visiting subtrees
```

Tree Terminology You MUST Know

```text
         1          ← Root
        / \
       2   3        ← Children of 1
      / \    \
     4   5    6     ← Leaves (no children)
Parent of 4 = 2
Subtree of 2 = {2, 4, 5}
Depth of 6 = 2 (root = depth 0)
Height of tree = 2
```

### 🧠 Representing a tree in CP

```cpp
/*
 * Tree Representation in Competitive Programming
 * Always use adjacency list for trees
 * For rooted trees: store parent separately OR skip parent during DFS
 */
#include <bits/stdc++.h>
using namespace std;
// Standard tree setup you'll use in EVERY tree DP problem
const int MAXN = 1e5 + 5;
vector<int> adj[MAXN];  // adjacency list
int parent[MAXN];
int n;  // number of nodes
void buildTree() {
    // Input: n-1 edges (0-indexed nodes: 0 to n-1)
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);  // undirected
    }
}
```

#### 💡 Intuition

DP on a rooted tree. Each node’s state depends on its children’s states, so you process bottom-up (leaves → root) with DFS.

### 🌿 Two Types

- Standard Tree DP: the answer at v depends only on its subtree.
- Re-rooting: you need the answer for every node as the root (two-pass DFS).

### 🧠 DP on Trees — The Pattern

DP on trees runs recursively. For each node, the state is computed from the states of its children. The fill order is naturally post-order (children before parent).

**General template:**

```cpp
// DFS computes dp for subtree rooted at node
void dfs(int node, int parent, vector<vector<int>>& adj) {
    // Initialise dp[node]
    for (int child : adj[node]) {
        if (child == parent) continue;
        dfs(child, node, adj);
        // Merge dp[child] into dp[node]
    }
}
```

### 🧠 How to think in tree DP

```mermaid
flowchart LR
  A["1. Define dp[node] for its subtree"] --> B["2. Base: dp[leaf]"]
  B --> C["3. Combine dp[child] into dp[node]"]
  C --> D["4. Answer: dp[root], or best over all nodes"]
```

The Golden Rule:

In Tree DP, you always ask: "If I know the answer for every child's subtree, how do I compute the answer for the current node?"

### 🔢 Maximum Independent Set on Tree

**Problem:** Select maximum subset of nodes such that no two adjacent nodes are selected.

```text
State:  dp[node][0] = max set size in subtree of node, node NOT selected
        dp[node][1] = max set size in subtree of node, node IS selected
Recurrence:
  dp[node][0] = Σ max(dp[child][0], dp[child][1])  ← child can be either
  dp[node][1] = 1 + Σ dp[child][0]                 ← child MUST be excluded
```

```cpp
vector<vector<int>> dp;  // dp[node][0/1]
vector<vector<int>> adj;

void dfs(int node, int parent) {
    dp[node][0] = 0;
    dp[node][1] = 1;
    for (int child : adj[node]) {
        if (child == parent) continue;
        dfs(child, node);
        dp[node][0] += max(dp[child][0], dp[child][1]);
        dp[node][1] += dp[child][0];
    }
}

int maxIndependentSet(int n) {
    dp.assign(n, vector<int>(2, 0));
    dfs(0, -1);
    return max(dp[0][0], dp[0][1]);
}
```

> 📁 Runnable file: `DSA Patterns/DP/Theory/15_Tree_Independent_Set.cpp`

### 🔢 Diameter of Tree via DP

**Problem:** Longest path between any two nodes in the tree.

```text
State:  depth[node] = longest path going DOWN from node into its subtree
Recurrence:
  For each node, consider all pairs of children:
  diameter candidate = depth[child1] + 1 + depth[child2] + 1
  depth[node] = 1 + max(depth[child]) over all children
```

```cpp
int diameter = 0;
vector<vector<int>> adj;

int dfs(int node, int parent) {
    int maxDepth1 = 0, maxDepth2 = 0;  // top 2 depths among children
    for (int child : adj[node]) {
        if (child == parent) continue;
        int d = dfs(child, node);
        if (d > maxDepth1) { maxDepth2 = maxDepth1;
maxDepth1 = d; }
        else if (d > maxDepth2) { maxDepth2 = d; }
    }
    diameter = max(diameter, maxDepth1 + maxDepth2);
    return maxDepth1 + 1;
}
```

> 📁 Runnable file: `DSA Patterns/DP/Theory/16_Tree_Diameter.cpp`

### 👀 How to recognise tree DP

Keywords: "tree" or "rooted tree", N nodes with N−1 edges, "subtree", "path between two nodes", "select nodes such that…", "no two adjacent", "max/min over all paths", "connected subtree".

| Question | State |
|---|---|
| Count or sum in a subtree | dp[node] |
| Include / exclude a node | dp[node][0/1] |
| Best path through a node | dp[node] = best downward path; combine the best two at the node |
| Select K nodes | dp[node][k] (tree knapsack) |
| Colour the nodes | dp[node][colour] |
| Answer for every node as root | rerooting: second DFS from parent to child |

### ⚠️ Edge cases and TLE

| Case | What to do |
|---|---|
| n = 1 | No edges; the root is a leaf. Answer from the base case |
| Star graph | Works normally, depth is 1 |
| Chain, depth 10^5 | Recursion may overflow the stack: use an iterative order or a larger stack |
| Negative weights | Clamp the child's contribution with max(0, dp[child]) |
| All weights negative | Start ans at LLONG_MIN, not 0 |
| N up to 10^5 | Plain tree DP is O(N), fine |
| Tree knapsack | O(N²) by the subtree-size argument, use for N ≤ 5000 |
| O(N) work per node | Becomes O(N²): only accept it when bounded by subtree sizes |

```cpp
/*
 * Iterative DFS using explicit stack
 * Use when tree can be a chain (depth = N = 1e5)
 * Computes subtree sizes as example
 *
 * Intuition:
 * - First pass: push nodes in DFS order (parent before children)
 * - Second pass: process in REVERSE order (children before parents)
 * - This mimics the bottom-up nature of recursive Tree DP
 *
 * TC: O(N)
 * SC: O(N) - no system recursion stack risk
 */
#include <bits/stdc++.h>
using namespace std;
const int MAXN = 1e5 + 5;
vector<int> adj[MAXN];
int sz[MAXN], par[MAXN];
int order[MAXN]; // DFS order
int n, cnt;
void solve() {
    cnt = 0;
    par[0] = -1;
    stack<int> st;
    st.push(0);
    // First pass: record DFS order
    while (!st.empty()) {
        int node = st.top(); st.pop();
        order[cnt++] = node;
        for (int child : adj[node]) {
            if (child == par[node]) continue;
            par[child] = node;
            st.push(child);
        }
    }
    // Second pass: process children before parents (bottom-up)
    for (int i = cnt - 1; i >= 0; i--) {
        int node = order[i];
        sz[node] = 1;
        for (int child : adj[node]) {
            if (child == par[node]) continue;
            sz[node] += sz[child];
        }
    }
}
```

Summary Cheatsheet

### ⚡ Tree DP reference

| Problem | State | Transition |
|---|---|---|
| Subtree size | dp[v] = size | dp[v] += dp[child] |
| Height | dp[v] = height | dp[v] = 1 + max(dp[child]) |
| Diameter | dp[v] = longest downward path | ans = max(ans, top1 + top2) |
| Maximum path sum | dp[v] = best downward sum | val[v] + max(0, dp[child]) |
| Independent set | dp[v][0/1] | [0] += max(c0, c1), [1] += c0 |
| Colouring | dp[v][colour] | child cannot use the same colour |
| Knapsack on a tree | dp[v][k] | merge child tables, O(N²) in total |

### 🎤 Interview Q&A

**Q1. How does the diameter DP find a path that does not pass through the root?**
dp[v] is the longest path that starts at v and goes down. A path between any two nodes has exactly one highest node. At that node the path is made of two downward branches into two different children. While computing dp[v], I keep the two longest branches and update a global answer with their sum. Every node gets a turn as the highest node, so the best path is found wherever it lies. The value returned to the parent is only the longest single branch, because a path that already uses two branches cannot be extended upwards.

**Q2. Explain rerooting with the sum of distances problem.**
First, root the tree at 0 and compute size[v] and the sum of distances from the root in one DFS. Now move the root from a parent p to its child c. All size[c] nodes in the subtree of c get one step closer, and the other N − size[c] nodes get one step farther. So ans[c] = ans[p] − size[c] + (N − size[c]). A second DFS from the root applies this formula to every edge, giving all answers in O(N) in place of O(N²). In general, rerooting works when the contribution of one child can be removed from its parent's value.

**Q3. Why is tree knapsack O(N²) and not O(N³)?**
Merging a child into its parent takes (current size of the parent part) × (size of the child) steps. Each step can be linked to a pair of nodes, one already merged and one in the child's subtree. A given pair of nodes is counted only once, at their lowest common ancestor. There are about N²/2 pairs, so all merges together cost O(N²). The condition is that loops run only to actual subtree sizes; looping to K every time gives O(N·K²).

## 🕸️ DP on Graphs and DAGs

### 🧠 Why graphs are different from trees

```text
Trees:                          Graphs:
- No cycles                     - Can have cycles
- N-1 edges                     - Can have 0 to N*(N-1)/2 edges
- Always connected              - May be disconnected
- Simple DFS works              - Need cycle detection / ordering
- Parent tracking = enough      - Need visited[] / topological order
- Always DAG (directed up)      - May have back edges (cycles!)
```

The Core Problem with Graphs and DP:

DP requires optimal substructure — subproblems must be solved before the current problem. In trees, DFS naturally gives this (children before parent). In graphs with cycles, there's NO natural ordering → you must break cycles first.

#### 💡 Intuition

In a DAG, process nodes in topological order. When you reach node v, all of its predecessors are already computed.

🔑 Every DP is secretly a DAG of dependencies, so recognizing this helps you design DP on graphs.

### 📊 The three types of graph DP

| Type | State | Examples |
|---|---|---|
| DP on a DAG | dp[v], processed in topological order | Longest path, counting paths |
| Graph with an extra state | dp[mask][node] | TSP, Hamiltonian path |
| Shortest path as DP | dist[v], dp[i][j] | Bellman-Ford, Floyd-Warshall, Dijkstra |

### 🧠 Graph representations for DP

```cpp
/*
 * Graph Representations used in DP problems
 *
 * Intuition:
 * - Adjacency list: O(V+E) space, best for sparse graphs (CP default)
 * - Adjacency matrix: O(V^2) space, best for Floyd-Warshall (dense/small V)
 * - Edge list: best for Bellman-Ford (iterate all edges)
 *
 * TC: Build = O(E), Query neighbors = O(degree) for adj list
 * SC: O(V+E) for adj list, O(V^2) for matrix
 */
#include <bits/stdc++.h>
using namespace std;
const int MAXN = 1e5 + 5;
const int INF = 1e9;
// Directed weighted graph (adj list)
vector<pair<int,int>> adj[MAXN];  // adj[u] = {v, weight}
int n, m;
// For Floyd-Warshall (small N only, N <= 500)
int dist[505][505];
void buildGraph() {
    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        // adj[v].push_back({u, w}); // only for undirected
    }
}
void buildMatrix() {
    cin >> n >> m;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            dist[i][j] = (i == j) ? 0 : INF;
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        dist[u][v] = w;
        // dist[v][u] = w; // undirected
    }
}
```

### 👀 How to recognise graph DP

| Clue | Algorithm |
|---|---|
| Shortest path with negative weights | Bellman-Ford |
| Shortest path between all pairs | Floyd-Warshall |
| Longest path in a DAG | Topological sort + DP |
| Count paths from A to B | Topological sort + DP, or memoised DFS |
| Visit all nodes exactly once | Bitmask DP (TSP) |
| Visit a chosen set of K nodes | Bitmask over the K nodes |
| Graph with cycles + DP | Condense SCCs, then DP on the DAG |
| Dependencies, prerequisites, ordering | Topological sort + DP |
| N ≤ 20 and subsets | Bitmask DP |

Red flags in the statement: a graph plus "optimise", "minimum cost to reach / visit", "number of ways", ordering constraints (a hidden DAG), or N ≤ 20 with "visit nodes".

```cpp
/*
 * MASTER DECISION FLOWCHART FOR GRAPH DP
 *
 * Step 1: Is graph a TREE?
 *   → Yes: Use Tree DP (previous guide)
 *   → No: Continue
 *
 * Step 2: Does graph have CYCLES?
 *   → No (DAG): Use Topo Sort + DP
 *   → Yes: Can we break cycles?
 *     → Find SCCs → Condense to DAG → DP
 *     → Or: Use Bitmask DP (encode visited state)
 *
 * Step 3: What are we optimizing?
 *   → Shortest path (non-negative)     : Dijkstra (greedy, not DP)
 *   → Shortest path (negative weights) : Bellman-Ford DP
 *   → All pairs shortest               : Floyd-Warshall DP
 *   → Longest path (DAG only)          : Topo + DP
 *   → Visit all nodes (N≤20)           : Bitmask DP
 *   → Count paths                      : Topo + DP or Memo DFS
 *
 * TC Summary:
 *   Topo + DP         : O(V + E)
 *   Bellman-Ford      : O(V * E)
 *   Floyd-Warshall    : O(V^3)     [use only V ≤ 500]
 *   Bitmask DP (TSP)  : O(2^N * N^2) [use only N ≤ 20]
 *   SCC + Condense    : O(V + E)
 */
```

➕ The same decision as a diagram:

```mermaid
flowchart TD
  A{"Is it a tree?"} -->|"yes"| B["Tree DP"]
  A -->|"no"| C{"Has cycles?"}
  C -->|"no, DAG"| D["Topological order + DP"]
  C -->|"yes"| E{"What is asked?"}
  E -->|"shortest path"| F["Bellman-Ford / Dijkstra / Floyd"]
  E -->|"visit all, N ≤ 20"| G["Bitmask DP"]
  E -->|"longest / count per component"| H["SCC condensation + DP"]
```

### ⚠️ Edge cases and TLE

| Case | What to do |
|---|---|
| Disconnected graph | Start from every unvisited node; check that the destination is reachable |
| Negative cycle | A relaxation in pass V proves it; nodes reachable from it have distance −INF |
| Self-loops in Floyd | Set dist[i][i] = 0; after the run, dist[i][i] < 0 means a negative cycle |
| Multiple edges | Keep the minimum weight in the matrix |
| Floyd-Warshall | V ≤ 500, about 1.25×10^8 steps |
| Bitmask | N ≤ 20 |
| Topological DP | V, E up to 10^5 or more |
| Bellman-Ford | Stop early when a pass changes nothing |
| No negative edges | Use Dijkstra, O(E log V) |

### ⚡ Graph DP reference

| Problem | Method | TC |
|---|---|---|
| Longest path in a DAG | topological order, dp[v] = max(dp[u] + w) | O(V+E) |
| Count paths S→T | dp[S] = 1, dp[v] += dp[u] | O(V+E) |
| Count paths (memo) | DFS + cache | O(V+E) |
| Shortest path, negative edges | Bellman-Ford | O(V·E) |
| All pairs | Floyd-Warshall | O(V³) |
| TSP | dp[mask][v] | O(2^N·N²) |
| Longest path with cycles, node counted once per component | SCC + condensation + DP | O(V+E) |
| Detect a negative cycle | V-th Bellman-Ford pass | O(V·E) |
| Detect a directed cycle | DFS with three colours | O(V+E) |

### 🎤 Interview Q&A

**Q1. Why can the longest path be found in a DAG but not in a general graph?**
In a DAG a topological order exists, so when I reach v all its predecessors are final and dp[v] = max(dp[u] + w) is correct in O(V+E). In a graph with cycles there is no such order, and with positive cycles the longest walk is infinite. If we ask for a simple path, the subproblems stop being independent, because the best path to u may already use v. That problem is NP-hard. For small N we can store the visited set in a bitmask, which restores a correct DP at exponential cost.

**Q2. In what sense is Bellman-Ford dynamic programming?**
Its state is dp[k][v], the shortest distance from the source to v using at most k edges. The transition is dp[k][v] = min(dp[k-1][v], dp[k-1][u] + w) over the edges into v. A shortest path without a negative cycle has at most V−1 edges, so V−1 rounds are enough. The usual code keeps one array, because using an already improved value only reaches the answer sooner. When the number of edges is limited, as in Cheapest Flights with K stops, the old layer must be kept separately, or one round could use several edges.

**Q3. Why must k be the outer loop in Floyd-Warshall?**
dp[k][i][j] means the shortest path from i to j whose inner nodes come only from the first k nodes. To move from k−1 to k we need all pairs for k−1 to be finished, since the path splits into i→k and k→j. If k is an inner loop, dist[i][j] is decided once, before better values for dist[i][k] or dist[k][j] are known, and the answer can be wrong. The matrix can be updated in place because row k and column k do not change during round k.

## 🎭 Bitmask DP

### 🧠 What Is Bitmask DP?

Bitmask DP is used when the state needs to track which elements from a small set have been used. The set is encoded as a bitmask — bit i is 1 if element i is included.

**When to use:** n ≤ 20 (usually ≤ 15 for time safety). State space is 2^n.

**General form:**

```text
State:   dp[mask][i] = something about a subset encoded by mask,
                       where i is the last element processed
Recurrence: iterate over all bits NOT in mask, add them one by one
```

### 🧠 Bit operations you must know

Example with n = 6 (binary 0110):

| Operation | Code | Result for n = 6 |
|---|---|---|
| Set bit i | n \| (1 << i) | i=0 → 7 (0111) |
| Clear bit i | n & ~(1 << i) | i=1 → 4 (0100) |
| Toggle bit i | n ^ (1 << i) | i=2 → 2 (0010) |
| Check bit i | n & (1 << i) | i=1 → 2, not zero, so it is set |
| Lowest set bit | n & (-n) | 2 |
| Remove the lowest set bit | n & (n - 1) | 4 |
| Count set bits | __builtin_popcount(n) | 2 |
| All k bits set | (1 << k) - 1 | k=3 → 7 |
| Power of two? | n > 0 && (n & (n - 1)) == 0 | 4 & 3 = 0, so 4 is |
| Iterate submasks | sub = (sub - 1) & mask until 0 | 6 → 4 → 2 → 0 |

> ⚠️ `mask ^ (1 << i)` removes element i only when it is present; otherwise it adds it. Use `mask & ~(1 << i)` when you are not sure.

#### 💡 Intuition

When n ≤ 20, represent subsets as bitmasks (integers). The state records which elements have been used.

### 🛠️ Core Bit Operations

| Operation | Meaning |
|---|---|
| mask \| (1 << i) | add element i |
| mask & (1 << i) | check element i |
| mask ^ (1 << i) | remove element i |
| \_\_builtin\_popcount(mask) | count elements |

#### 👀 When to Recognize It

- ✅ n ≤ 20 and you must try all subsets/permutations
- ✅ TSP, assignment problems
- ✅ “Visit all nodes/cities exactly once”
- ✅ “Assign tasks to workers”

### 🧠 Why bits and DP work together

```text
Normal DP state:    dp[i] = answer for first i elements
                    dp[i][j] = answer using i elements with property j
Bitmask DP state:   dp[mask] = answer for the SUBSET of elements
                    represented by bits in mask
                    If bit i is SET in mask → element i is "used/visited"
                    If bit i is CLEAR       → element i is "unused"
WHY BITMASK?
→ Subset problems: 2^N subsets, can't try all explicitly
→ Track visited nodes in graph (TSP)
→ Track which items are chosen (assignment problems)
→ Represent states compactly for exponential state spaces
WHEN TO USE:
→ N ≤ 20 (2^20 = 1M, manageable)
→ N ≤ 25 (with optimizations, meet-in-middle)
→ Problem says "subset", "assign", "visit each exactly once"
→ Exponential state space that needs memoization
```

### 💻 Subset iteration patterns

```cpp
/*
 * All Subset Iteration Patterns
 * These are the LOOPS you will use in every Bitmask DP
 *
 * Intuition:
 * - mask represents a set of elements
 * - We need to iterate: all subsets, all supersets,
 *   or all ways to split a mask into two parts
 * - These patterns are O(3^N) total across all masks
 *   (each element is: in neither, in first, or in second subset)
 *
 * TC: Iterating all subsets of all masks = O(3^N)
 * SC: O(1) per pattern (just loop variables)
 */
#include <bits/stdc++.h>
using namespace std;
void subsetPatterns(int n) {
    int full = (1 << n) - 1;
    // Pattern 1: Iterate ALL masks
    for (int mask = 0; mask < (1 << n); mask++) {
        // process mask
    }
    // Pattern 2: Iterate ALL subsets of a given mask
    // (including empty set, excluding mask itself)
    auto allSubsets = [](int mask) {
        for (int sub = mask; sub > 0; sub = (sub - 1) & mask) {
            // process sub (sub is a subset of mask)
            // when sub=0, loop ends (0 & mask = 0 = sub again → infinite!)
            // that's why condition is sub > 0
        }
        // handle empty subset separately if needed
    };
    // Pattern 3: Iterate all single-bit positions set in mask
    auto allBits = [](int mask) {
        for (int tmp = mask; tmp; tmp &= (tmp - 1)) {
            int lowest = tmp & (-tmp);  // isolate lowest set bit
            int bit_pos = __builtin_ctz(tmp); // position of lowest bit
            // process bit_pos
        }
    };
    // Pattern 4: Iterate submasks for DP (SOS style)
    // For each mask, split into two complementary subsets
    auto splitMask = [](int mask) {
        for (int sub = mask; sub > 0; sub = (sub - 1) & mask) {
            int complement = mask ^ sub;  // other part of the split
            // sub | complement == mask, sub & complement == 0
        }
    };
}
```

### 🔢 Travelling Salesman Problem (TSP)

**Problem:** Visit all n cities exactly once, return to start. Minimise total distance. n ≤ 20.

```text
State:      dp[mask][i] = min cost to visit exactly the cities in mask,
                          ending at city i (0-based)
Recurrence: dp[mask | (1<<j)][j] = min(dp[mask | (1<<j)][j],
                                       dp[mask][i] + dist[i][j])
            for all j not in mask
Base:       dp[1<<0][0] = 0  (start at city 0, only city 0 visited)
Answer:     min over all i of (dp[(1<<n)-1][i] + dist[i][0])
```

```cpp
int tsp(vector<vector<int>>& dist) {
    int n = dist.size();
    int FULL = (1 << n) - 1;
    vector<vector<int>> dp(1 << n, vector<int>(n, INT_MAX / 2));
    dp[1][0] = 0;  // start at city 0

    for (int mask = 1; mask <= FULL; mask++) {
        for (int i = 0; i < n; i++) {
            if (!(mask & (1 << i))) continue;       // i not in mask
            if (dp[mask][i] == INT_MAX / 2) continue; // unreachable
            for (int j = 0; j < n; j++) {
                if (mask & (1 << j)) continue;       // j already visited
                int newMask = mask | (1 << j);
                dp[newMask][j] = min(dp[newMask][j], dp[mask][i] + dist[i][j]);
            }
        }
    }

    int ans = INT_MAX;
    for (int i = 1; i < n; i++)
        if (dp[FULL][i] != INT_MAX / 2)
            ans = min(ans, dp[FULL][i] + dist[i][0]);
    return ans;
}
```

**Time:** O(2^n × n^2) | Space: O(2^n × n)

> 📁 Runnable file: `DSA Patterns/DP/Theory/19_TSP.cpp`

### 🔢 Assignment Problem / Minimum Cost Matching

**Problem:** Assign n tasks to n workers (one each). Minimise total cost.

```text
State:      dp[mask] = min cost to assign tasks in mask to
                       first popcount(mask) workers
Recurrence: let i = popcount(mask) - 1 (current worker, 0-based)
            dp[mask] = min over all j in mask:
                dp[mask ^ (1<<j)] + cost[i][j]
Base:       dp[0] = 0
```

```cpp
int assignmentProblem(vector<vector<int>>& cost) {
    int n = cost.size();
    vector<int> dp(1 << n, INT_MAX);
    dp[0] = 0;

    for (int mask = 1; mask < (1 << n); mask++) {
        int i = __builtin_popcount(mask) - 1;  // current worker
        for (int j = 0; j < n; j++) {
            if (!(mask & (1 << j))) continue;  // j not in mask
            if (dp[mask ^ (1 << j)] == INT_MAX) continue;
            dp[mask] = min(dp[mask], dp[mask ^ (1 << j)] + cost[i][j]);
        }
    }
    return dp[(1 << n) - 1];
}
```

> 📁 Runnable file: `DSA Patterns/DP/Theory/20_Assignment_Problem.cpp`

### 👀 How to recognise bitmask DP

Triggers: N ≤ 20 (or 25), "visit each exactly once", "assign each item to one slot", "partition into subsets", "subset with property X", "minimum cost to cover all".

| Problem | State |
|---|---|
| Assignment | dp[mask] |
| TSP / Hamiltonian path | dp[mask][last] |
| Set cover | dp[mask] = covered elements |
| Maximum subset XOR | linear basis, no mask needed |
| Sum over all submasks | SOS, O(N·2^N) |
| Tiling a grid | dp[column][mask] |

> 🔑 If you need to know **which** items are used, use a mask. If only **how many** matters, a counter is enough.

### 💻 Universal bitmask template

```cpp
/*
 * UNIVERSAL BITMASK DP TEMPLATE
 *
 * Fill in the blanks for your specific problem.
 *
 * TC: O(2^N * N) for single-index, O(2^N * N^2) for two-index
 * SC: O(2^N) or O(2^N * N)
 */
#include <bits/stdc++.h>
using namespace std;
const int MAXN = 20;
const int INF = 1e9;
int n;
// ── CHOOSE YOUR STATE ──
// int dp[1 << MAXN];         // dp[mask]
// int dp[1 << MAXN][MAXN];   // dp[mask][v]
void bitmaskDP() {
    int full = (1 << n);
    // ── INITIALIZE ──
    // fill(dp, dp + full, INF);  or 0
    // dp[initial_mask][start] = base_value;
    for (int mask = 0; mask < full; mask++) {
        // ── SKIP INVALID STATES ──
        // if (dp[mask] == INF) continue;
        // ── TRANSITION ──
        for (int i = 0; i < n; i++) {
            if (mask & (1 << i)) continue; // i already used
            int newMask = mask | (1 << i);
            // dp[newMask] = min/max/+= f(dp[mask], cost[i]);
        }
    }
    // ── ANSWER ──
    // dp[full - 1] or min over dp[full-1][v]
}
```

### ⚠️ Edge cases and TLE

| Topic | Rule |
|---|---|
| N = 0 | Handle separately; the full mask is 0 |
| Distances | Skip states equal to INF; if the final value is INF, no tour exists |
| SOS | F[0] contains only the empty subset |
| Overflow | Counting needs long long or a modulus |
| N ≤ 15 | O(2^N·N²) is safe |
| N ≤ 20 | O(2^N·N) ≈ 2×10^7 is safe; O(2^N·N²) ≈ 4×10^8 is borderline |
| N ≤ 25 | Try O(2^N) or meet in the middle |
| N > 25 | A full mask over all items is not possible |
| Memory | int dp[1<<20][20] = 80 MB, dp[1<<20] = 4 MB, dp[1<<23] = 32 MB; stay below the limit (often 256 MB, sometimes 64 MB) |

### ⚡ Bitmask DP reference

| Problem | State | TC |
|---|---|---|
| Assignment | dp[mask], worker = popcount(mask) | O(N·2^N) |
| TSP, counting Hamiltonian paths | dp[mask][v] | O(N²·2^N) |
| Set cover with M sets | dp[mask] | O(M·2^N) |
| SOS | F[mask] | O(N·2^N) |
| Maximum XOR | basis[32] | O(N·32) |
| Subsets with AND = 0 | SOS over supersets + inclusion-exclusion | O(N + B·2^B) |
| Domino tiling | dp[column][mask] | O(M·3^N), or O(N·M·2^N) cell by cell |
| Hamiltonian cycle exists | dp[full][v] and edge v→start | O(N²·2^N) |
| Partition into K equal subsets | dp[mask] = sum in the current group | O(N·2^N) |

### 🎤 Interview Q&A

**Q1. Why does TSP need `dp[mask][last]`? Why is `dp[mask]` not enough?**
The cost of the next step depends on the city we are standing in, so two tours that visited the same set but ended in different cities are different situations. With dp[mask] alone I would not know which distance to add. The assignment problem is different: worker i is always the number of set bits in the mask, so the position is implied and dp[mask] is enough. The general rule is that the state must contain everything the future cost depends on, and nothing more.

**Q2. How do you get from O(N!) to O(2^N·N²) for TSP?**
Brute force treats every order of cities as different. But once a set of cities has been visited and the last city is known, the order inside the set does not affect the future. All those orders collapse into one state that stores only the cheapest. There are 2^N sets and N possible last cities, and each state tries N next cities. For N = 20 this is about 4×10^8 steps instead of 2.4×10^18.

**Q3. Enumerating all submasks of all masks costs O(3^N). Where does the 3 come from, and how does SOS improve it?**
For each element there are three possibilities: not in the mask, in the mask but not in the submask, or in both. That gives 3^N pairs. If I only need a sum over submasks, SOS adds one bit at a time: for bit i, every mask with that bit receives the value of the mask without it. After processing bit i, F[mask] contains all submasks that differ only in bits 0..i. This costs O(N·2^N). SOS does not help when I need to combine two specific parts, dp[sub] + dp[mask ^ sub]; that still needs the 3^N enumeration.

## 🧱 Tiling DP

### 🧠 What is tiling DP?

Tiling DP counts (or optimises) the ways to cover a board completely with given tiles, without overlaps. We fill the board from left to right. A tile may stick out into the next column, and this **spillover** is the only information about the past that the future needs. For one or two rows a number or a small state is enough; for more rows it is a bitmask.

| Flavour | State | Example |
|---|---|---|
| 1D strip | dp[i] = ways for length i | 1×N with tiles of sizes 1 and 2 |
| Fixed small height | dp[i] or dp[i][shape] | 2×N and 3×N boards |
| General board | dp[column][mask], or cell by cell | N×M dominoes |

➕ Two ways to finish a 2×N domino board:

```text
last column vertical            last two columns horizontal

[ 2×(N-1) board ][|]            [ 2×(N-2) board ][ ═══ ]
                 [|]                             [ ═══ ]
     dp[N-1] ways                     dp[N-2] ways
```

### 👀 How to recognise tiling DP

Triggers: "number of ways to tile / fill / cover a board", dominoes or trominoes, one small dimension, "modulo 10^9+7".

| Board | Method |
|---|---|
| 1×N | 1D DP, one term per tile size |
| 2×N | Fibonacci-like, or 3 states with trominoes |
| 3×N | profile with 2³ states, O(N·8) states |
| N×M with the smaller side ≤ 10–12 | broken profile |
| 2^k × 2^k with one missing cell | divide and conquer with L-trominoes (a construction, not DP) |

### 🧠 How to derive a recurrence

1. Look at the **last column** and list every way it can be covered.
2. For each way, find what remains: a smaller full board, or a board with a jagged edge.
3. If a jagged edge appears, give it its own state.
4. Write the base cases for the smallest boards and check them by hand.

For the 2×N board with 1×2 dominoes: one vertical domino leaves dp[N−1]; two horizontal dominoes leave dp[N−2]. So dp[N] = dp[N−1] + dp[N−2].

### 📊 Small examples to check your code

| Board | Tiles | Values for N = 1, 2, 3, 4 |
|---|---|---|
| 1×N | 1, 2 | 1, 2, 3, 5 |
| 2×N | dominoes | 1, 2, 3, 5 |
| 2×N | dominoes + 2×2 squares | 1, 3, 5, 11 |
| 2×N | dominoes + L-trominoes | 1, 2, 5, 11 |
| 3×N | dominoes | 0, 3, 0, 11 |
| 4×N | dominoes | 1, 5, 11, 36 |

> ⚠️ Correction: the source summary said that 2×N with 1×2 dominoes **and** 2×2 squares also follows dp[n−1] + dp[n−2]. That is true only when the dominoes may be placed vertically only. With horizontal dominoes allowed, two columns can be closed in two ways (two horizontals or one square), so dp[n] = dp[n−1] + 2·dp[n−2].

### ⚡ Tiling reference

| Problem | Recurrence | TC |
|---|---|---|
| 1×N, any tile sizes | dp[i] = Σ dp[i − s] | O(N·K) |
| 2×N dominoes | dp[i] = dp[i−1] + dp[i−2] | O(N) |
| 2×N dominoes + squares | dp[i] = dp[i−1] + 2·dp[i−2] | O(N) |
| 2×N dominoes + trominoes | dp[i] = 2·dp[i−1] + dp[i−3] | O(N) |
| 3×N dominoes | 8 profile states | O(N·64) |
| N×M dominoes | broken profile | O(M·N·2^N) |
| Staircase, up to K steps | dp[i] = Σ dp[i−1..i−K] | O(N·K) time, O(K) space |
| 2^k×2^k, one cell missing | place one tromino in the centre, 4 quadrants | O(N²), N = side |

> 💡 Pro tip: always put the **smaller** dimension into the bitmask. A 10×1000 board is easy with 2^10 states and impossible with 2^1000.

### 🎤 Interview Q&A

**Q1. Explain broken profile DP.**
I process the board cell by cell. The mask describes the border between filled and unfilled cells: for rows below the current one it says whether the cell in the current column is already covered, and for rows above it says whether the cell in the next column is covered. At each cell there are few choices. If it is covered, clear its bit and go on. If it is empty, place a horizontal domino, which sets the bit for the next column, or a vertical one, which marks the cell below. Every cell has O(1) transitions per mask, so the total is O(N·M·2^N), better than comparing all pairs of column masks.

**Q2. Where does 2·dp[n−1] + dp[n−3] come from for dominoes and trominoes?**
Let D[n] be the full boards and J[n] the boards with one extra cell sticking out in one fixed row. The last piece gives D[n] = D[n−1] + D[n−2] + 2·J[n−1], where the 2 is for the two mirrored shapes, and J[n] = D[n−2] + J[n−1]. Subtracting the equation for D[n−1] from the one for D[n] removes J: D[n] − D[n−1] = D[n−1] − D[n−3] + 2·D[n−3]. So D[n] = 2·D[n−1] + D[n−3]. In an interview the two-state version is easier to justify than the closed formula.

## 🔟 Digit DP

### 🧠 What is digit DP?

Digit DP counts the integers in [L, R] that satisfy a condition on their digits, even when R is 10^18. We build the number digit by digit from the left and remember only the few facts that matter.

> 🔑 count(L..R) = count(0..R) − count(0..L−1)

#### 💡 Intuition

Count integers in [L, R] that satisfy a digit-based property.

🔑 Key reduction: count(L, R) = count(0, R) − count(0, L−1).

```text
State: dp[pos][tight][...property states...]
  pos   = current digit position (left to right)
  tight = are we still bounded by N's digits?
  extra = property-specific info (digit sum, last digit, used-digit mask, ...)
```

### 🧠 The core states of every digit DP

| State | Meaning |
|---|---|
| pos | index of the digit we are choosing now, from left to right |
| tight | 1 if the prefix equals the prefix of N, so the digit is limited by N's digit; 0 if any digit 0–9 is allowed |
| started | 1 if a non-zero digit was already placed; 0 while we are still in leading zeros |
| extra | what the condition needs: sum mod K, last digit, mask of used digits, remainder |

➕ How `tight` changes for N = 325:

```mermaid
flowchart LR
  A["pos 0, tight, limit 3"] -->|"digit 0-2"| B["pos 1, free, limit 9"]
  A -->|"digit 3"| C["pos 1, tight, limit 2"]
  C -->|"digit 0-1"| D["pos 2, free, limit 9"]
  C -->|"digit 2"| E["pos 2, tight, limit 5"]
  B --> D
```

Once a prefix becomes smaller than the prefix of N, it is free forever. The number of states is small: about 18 × 2 × 2 × |extra|.

### 💻 Universal digit DP template

```cpp
/*
 * Universal Digit DP Template
 *
 * Intuition:
 * - Convert N to string of digits for easy indexing
 * - Recursive function: solve(pos, tight, started, ...extra states)
 * - At each position, try placing digit d from 0 to limit
 *   where limit = digit[pos] if tight=1, else 9
 * - If tight=1 and d < digit[pos]: tight becomes 0 for next call
 * - If tight=1 and d == digit[pos]: tight stays 1 for next call
 * - Use memoization: memo[pos][tight][started][...extra]
 * - Base case: pos == len → check if formed number is valid → return 1/0
 *
 * TC: O(len * 2 * 2 * extra_states * 10)  [10 digits tried at each state]
 * SC: O(len * 2 * 2 * extra_states)
 */
#include <bits/stdc++.h>
using namespace std;
string num;             // the upper bound N as string
int memo[20][2][2];     // memo[pos][tight][started] — extend for extra states
// NOTE: reset memo to -1 before each call to solve(0, 1, 0)
int solve(int pos, int tight, int started) {
    // Base case: all digits placed
    if (pos == (int)num.size()) {
        return started ? 1 : 0;  // started=0 means number is 0 (not counted usually)
    }
    // Return memoized result
    if (memo[pos][tight][started] != -1)
        return memo[pos][tight][started];
    // Determine digit limit at this position
    int limit = tight ? (num[pos] - '0') : 9;
    int result = 0;
    for (int d = 0; d <= limit; d++) {
        int newTight   = tight && (d == limit);
        int newStarted = started || (d != 0);
        // ── PROBLEM-SPECIFIC LOGIC HERE ──
        // e.g., check if d is valid given current state
        // update running sum, last digit, etc.
        result += solve(pos + 1, newTight, newStarted);
    }
    return memo[pos][tight][started] = result;
}
long long countUpTo(long long N) {
    if (N < 0) return 0;
    num = to_string(N);
    memset(memo, -1, sizeof(memo));
    return solve(0, 1, 0);
}
long long countRange(long long L, long long R) {
    return countUpTo(R) - countUpTo(L - 1);
}
```

Checklist: convert N to a string → reset the memo to −1 → define what is stored in extra → decide how leading zeros are treated → base case at pos == length → answer count(R) − count(L−1).

### 👀 How to recognise digit DP

Triggers: "count numbers in [L, R]", R up to 10^18, and a condition on digits.

| Condition | Extra state |
|---|---|
| Digit sum divisible by K | sum % K |
| Exactly K digits of a kind | counter |
| Relation between neighbouring digits | last digit (with a sentinel for "none") |
| All digits different | mask of 2^10 |
| Number divisible by K | remainder % K |
| Palindromes | choose the first half of the digits |
| Exactly K non-zero digits | number of non-zero digits |

### ⚡ Digit DP reference

| Problem | Extra state | States (18 digits) |
|---|---|---|
| Without digit 4 | none | 18·2·2 |
| Digit sum % K | sum % K | 18·4·K |
| No two adjacent equal digits | last digit | 18·4·11 |
| Unique digits | used mask | 18·4·1024 |
| Divisible by K | remainder | 18·4·K |
| Stepping numbers | last digit | 18·4·11 |
| Sum of all numbers | (count, sum) pair as the value | 18·4 |
| K non-zero digits | counter | 18·4·(K+1) |
| Pairs with XOR ≤ K | bits instead of digits, three tight flags | 60·8 |

### 🎤 Interview Q&A

**Q1. Why do we need the `tight` flag? Can its states be memoised?**
tight tells whether the prefix built so far equals the prefix of N. If it does, the next digit cannot exceed N's digit; if the prefix is already smaller, the rest is free. States with tight = 1 lie on one single path, so each is visited only once and storing them gains nothing, although it is harmless if tight is part of the key. States with tight = 0 do not depend on N at all, so they give all the reuse. If I store only free states and index them by the number of remaining digits, I can even keep the memo between many queries.

**Q2. When do leading zeros matter?**
They matter when zero changes the condition. For "digit sum divisible by K", a leading zero adds nothing, so started is needed only to exclude the number 0. For "all digits different", 007 has two leading zeros that must not count as repeated digits, so the mask is updated only after the number has started. The same holds for "count zeros" or "no two adjacent equal digits". A quick test is to compare how the program treats 7 and 007.

**Q3. How do you compute the sum of all valid numbers, not only how many there are?**
Return a pair from each state: the count of valid suffixes and the sum of their values. When digit d is placed with r positions to its right, each of the count suffixes gains d·10^r, so sum += childSum + d·10^r·childCount. Both parts depend only on the state, so memoisation still works. For the sum of squares I would return three values: count, sum and sum of squares, and expand (a+b)².

## 🧊 Multidimensional DP

### 🧠 What is multidimensional DP?

Each independent quantity that affects the future becomes one dimension.

| Dimensions | Typical state | Example |
|---|---|---|
| 1D | dp[i] | House robber, LIS |
| 2D | dp[i][j] or dp[i][w] | LCS, knapsack |
| 3D | dp[i][w][v], dp[i][k][holding] | Two-constraint knapsack, stocks with K transactions |
| 4D | dp[r1][c1][r2][c2] | Two agents (usually reducible to 3D) |

> 🔑 Add a dimension only when two situations with the same current state could need **different future decisions**. If a value can be computed from the others, do not store it.

### 🧠 Five steps to design the dimensions

1. List everything that changes while you process the input.
2. Remove what can be derived from the rest (in cherry pickup, c2 = r1 + c1 − r2).
3. Write the transition for each dimension.
4. Estimate time = states × transitions, and memory = states × bytes.
5. Remove a dimension with a rolling array if only the previous layer is used.

Memory guide: 100³ ints = 4 MB is fine, 100⁴ ints = 400 MB is too much. Time guide: keep states × transitions around 10^8.

### 📊 Rolling arrays: which direction?

```mermaid
flowchart LR
  A["Drop the item dimension"] --> B{"May the item be reused?"}
  B -->|"No"| C["iterate every capacity backward"]
  B -->|"Yes"| D["iterate capacity forward"]
```

### 👀 How to recognise it

"At most W weight **and** at most V volume", "exactly K items / transactions / steps", "two people walk at the same time", "three strings".

| Extra information | Dimension |
|---|---|
| Second limited resource | capacity 2 |
| Exact number of choices | count k |
| Second agent | position of agent 2 |
| Holding or not holding, on or off | 0/1 flag |
| Number of steps used | step |

### ⚡ Multidimensional DP reference

| Problem | State | TC | SC after optimisation |
|---|---|---|---|
| Two-constraint knapsack | dp[w][v] | O(N·W·V) | O(W·V) |
| Stock with K transactions | dp[k][holding] | O(N·K) | O(K) |
| Cherry pickup | dp[r1][c1][r2] | O(N³) | O(N²) |
| 3D grid path | dp[l][r][c] | O(L·R·C) | O(R·C) |
| Knapsack with exactly K items | dp[w][k] | O(N·W·K) | O(W·K) |
| Painter's partition | dp[i][k] | O(N²·K) | O(N·K) |
| Paths with exactly K steps | dp[r][c] per step | O(N·M·K) | O(N·M) |
| LCS of three strings | dp[i][j][k] | O(N·M·L) | O(M·L) |
| Two robots | dp[c1][c2] per row | O(N·M²) | O(M²) |
| LIS with sum and parity limits | dp[i][s][p] | O(N²·S·P) | O(N·S·P) |

### 🎤 Interview Q&A

**Q1. In Cherry Pickup, why can't you run the best single path twice?**
After taking the best first path, the grid has changed, and the best second path on the remaining grid may be worse in total than two slightly weaker paths that share the work better. So the two walks must be optimised together. I view the return trip as a second person who also starts at the top-left corner. Both move at the same time, so after t steps r1+c1 = r2+c2 = t. That removes one of the four coordinates and gives O(N³) states with four transitions. If both stand on the same cell, its value is added once.

**Q2. How do you add an "exactly K items" constraint to knapsack?**
Add a dimension for the count: dp[w][k] is the best value with weight at most w and exactly k items. Taking an item moves from dp[w − weight][k−1] to dp[w][k]. All states except k = 0 start at minus infinity, because "exactly" means an unreachable count must stay invalid. Both w and k are iterated backwards to use each item once. If "at most K" is wanted, I take the maximum over all k, or initialise everything with zero.

## 💰 DP + Greedy

### 🧠 Pure greedy, pure DP, or both?

| | Greedy | DP | DP + Greedy |
|---|---|---|---|
| Decision | take the locally best choice, never reconsider | try all choices, remember results | greedy orders or reduces the choices, DP decides |
| When it is correct | the greedy choice property holds | optimal substructure is enough | a sort order makes the DP simple |
| Typical cost | O(N) or O(N log N) | O(N²), O(N³) | often O(N log N) |
| Examples | fractional knapsack, activity selection | 0/1 knapsack, LCS | LIS, weighted job scheduling, envelopes |

> 🔑 The usual combination is **sort first, then DP**, or a DP whose transition is a greedy choice.

### 📊 The 4 core patterns

| Pattern | Idea | Problems |
|---|---|---|
| P1 Sort + DP | sorting creates the order that DP needs | Weighted jobs, envelopes |
| P2 Greedy state + binary search | keep only the best candidate per length | LIS with tails |
| P3 Exchange argument | a proof that a sort order is optimal | Job sequencing, Huffman, fractional knapsack |
| P4 Greedy inside DP transitions | always extend the best finished state | Dijkstra, Prim |

### 👀 Signals

| Problem says | Method |
|---|---|
| "longest increasing" | DP + binary search |
| "non-overlapping jobs with profit" | sort by end + DP + binary search |
| "one fits inside another" | sort + 2D LIS |
| "connect / merge with minimum total cost" | min-heap (Huffman) |
| "minimum number of jumps" | greedy level scan |
| "arrange to get the largest / smallest" | sort with an exchange comparator |
| "partition so that each letter is in one part" | last occurrence |
| "circular route with fuel" | running sum + reset |

### 🧠 The exchange argument template

1. Let G be the greedy solution and S* an optimal solution that agrees with G for as long as possible.
2. Find the first place where they differ: G chose A, S* chose B.
3. Swap B for A in S*.
4. Show that the result is still **valid** and **not worse**.
5. Now S* agrees with G for one more step, which contradicts the choice of S*, or repeat until S* = G.

It proves job sequencing by profit, the concatenation order for the largest number, and merging the two shortest ropes first.

### ⚡ DP + greedy reference

```text
Problem                        | Approach               | TC
───────────────────────────────|────────────────────────|──────────────
LIS (length only)              | Greedy + Binary Search | O(N log N)
LIS (O(N^2) DP)                | DP, dp[i]=LIS ending i | O(N^2)
Weighted Job Scheduling        | Sort end + DP + BS     | O(N log N)
Russian Doll Envelopes         | Sort + 2D LIS          | O(N log N)
Job Sequencing (max profit)    | Sort profit + DSU      | O(N log N)
Min Platforms (trains)         | Sort arr+dep, 2-ptr    | O(N log N)
Min Cost Connect Ropes         | Min-heap greedy        | O(N log N)
Jump Game II (min jumps)       | Greedy level scan      | O(N)
Partition Labels               | Last occurrence greedy | O(N)
Gas Station (circular)         | Running sum + reset    | O(N)
Largest Number                 | Exchange argument sort | O(N log N * K)
```

### 🎤 Interview Q&A

**Q1. How do you decide whether a greedy solution is safe or DP is needed?**
I look for a counterexample first. For coin change with coins {1, 3, 4} and amount 6, greedy takes 4+1+1 while 3+3 is better, so greedy fails and DP is needed. If I find no counterexample, I try an exchange argument: show that any optimal solution can be changed to include the greedy choice without getting worse. If the argument works, greedy is correct and faster. If a local choice restricts later choices in a way I cannot repair, I use DP.

**Q2. In Russian Doll Envelopes, why are equal widths sorted by decreasing height?**
After sorting by width, the problem becomes LIS on heights. But two envelopes with the same width cannot be nested. If equal widths were sorted by increasing height, LIS could pick both, for example (3,4) and (3,5). With decreasing height inside each width, any increasing subsequence contains at most one envelope per width. Then LIS with binary search gives O(N log N).

**Q3. Walk through weighted job scheduling.**
Sort jobs by end time. dp[i] is the best profit using the first i jobs. For job i, either skip it, dp[i−1], or take it and add dp[j], where j is the number of jobs that end no later than its start. Because the end times are sorted, j is found with binary search. The total is O(N log N). Plain greedy by end time only works when all profits are equal, since a long job with a very high profit can beat many short ones.

## ➕ Prefix Sums, Deque, Fenwick and Segment Trees in DP

#### 💡 Intuition

When a transition sums a range of earlier DP values, keep prefix sums of the DP array so each transition costs O(1) instead of O(k).

#### 👀 When to Recognize It

- ✅ dp[i] depends on the sum of dp[j] over a range [l, r]
- ✅ You need range sums of the DP array itself

This is the most advanced pattern. The recurrence is already correct but too slow, so a data structure speeds up the transition.

### 🧠 Why combine DP with these trees?

A transition such as dp[i] = 1 + max(dp[j]) over j < i with a[j] < a[i] needs O(N) per state, O(N²) in total. If the condition is a **range of values**, a tree indexed by value answers the maximum or sum of that range in O(log N), so the whole DP takes O(N log N).

| Pattern | Tree is indexed by | Query |
|---|---|---|
| Best previous smaller value (LIS) | value | prefix maximum |
| Count of previous smaller values | value | prefix sum |
| Best of the previous row in a window | position | range maximum |

| | Fenwick tree | Segment tree |
|---|---|---|
| Queries | prefix sum, prefix maximum | any range, any associative merge |
| Updates | point | point or range (lazy) |
| Code size | about 10 lines | about 40 lines |
| Time per operation | O(log N) | O(log N) |
| Space | O(N) | O(N) |

```cpp
/*
 * Fenwick Tree (BIT) and Segment Tree — Core Building Blocks
 * These are used AS TOOLS inside DP solutions.
 *
 * Fenwick Tree:
 * - Point update + Prefix query: O(log N) each
 * - Best for: sum, max over prefix [1..i]
 *
 * Segment Tree:
 * - Range update + Range query: O(log N) each
 * - Best for: max, min, sum over ANY range [l..r]
 * - Lazy propagation for range updates
 *
 * Intuition for combining with DP:
 * - DP processes elements left to right (or in some order)
 * - For each new element, we need: "best dp value seen so far
 *   among elements satisfying some condition"
 * - That condition maps to a RANGE in sorted/coordinate space
 * - We query that range and update the structure with new dp value
 *
 * TC for each: O(log N) per operation
 * SC for each: O(N)
 */
#include <bits/stdc++.h>
using namespace std;
// ─── FENWICK TREE (MAX version) ───────────────────────────────
struct FenwickMax {
    int n;
    vector<int> tree;
    FenwickMax(int n) : n(n), tree(n + 1, 0) {}
    // Update index i with value v (1-indexed)
    void update(int i, int v) {
        for (; i <= n; i += i & (-i))
            tree[i] = max(tree[i], v);
    }
    // Query max in prefix [1..i]
    int query(int i) {
        int res = 0;
        for (; i > 0; i -= i & (-i))
            res = max(res, tree[i]);
        return res;
    }
};
// ─── FENWICK TREE (SUM version) ───────────────────────────────
struct FenwickSum {
    int n;
    vector<long long> tree;
    FenwickSum(int n) : n(n), tree(n + 1, 0) {}
    void update(int i, long long v) {
        for (; i <= n; i += i & (-i))
            tree[i] += v;
    }
    long long query(int i) {
        long long res = 0;
        for (; i > 0; i -= i & (-i))
            res += tree[i];
        return res;
    }
    // Range sum [l..r]
    long long query(int l, int r) {
        return query(r) - query(l - 1);
    }
};
// ─── SEGMENT TREE (MAX version) ──────────────────────────────
struct SegTree {
    int n;
    vector<int> tree;
    SegTree(int n) : n(n), tree(2 * n, 0) {}
    // Update position i (0-indexed) with value v
    void update(int i, int v) {
        i += n;
        tree[i] = max(tree[i], v);
        for (i >>= 1; i >= 1; i >>= 1)
            tree[i] = max(tree[2*i], tree[2*i+1]);
    }
    // Query max in [l, r] (0-indexed, inclusive)
    int query(int l, int r) {
        int res = 0;
        for (l += n, r += n + 1; l < r; l >>= 1, r >>= 1) {
            if (l & 1) res = max(res, tree[l++]);
            if (r & 1) res = max(res, tree[--r]);
        }
        return res;
    }
};
```

### 🔢 Longest Increasing Subsequence — Optimised with BIT/Segment Tree

Sometimes DP transitions require range max/min queries which can be answered with a Fenwick Tree instead of iterating.

LIS counting with Fenwick Tree — O(n log n):

```cpp
// Count total number of LIS
// Uses BIT to query max dp value in range [0, arr[i]-1]
int lisWithBIT(vector<int>& arr) {
    int n = arr.size();
    // Coordinate compress arr
    vector<int> sorted = arr;
    sort(sorted.begin(), sorted.end());
    sorted.erase(unique(sorted.begin(), sorted.end()), sorted.end());
    int m = sorted.size();

    auto compress = [&](int x) {
        return lower_bound(sorted.begin(), sorted.end(), x) - sorted.begin() + 1;
    };

    // BIT for range max queries
    vector<int> bit(m + 1, 0);
    auto update = [&](int i, int val) {
        for (; i <= m; i += i & (-i)) bit[i] = max(bit[i], val);
    };
    auto query = [&](int i) {
        int res = 0;
        for (; i > 0; i -= i & (-i)) res = max(res, bit[i]);
        return res;
    };

    int ans = 0;
    for (int x : arr) {
        int cx = compress(x);
        int best = query(cx - 1) + 1;  // max LIS ending before x
        ans = max(ans, best);
        update(cx, best);
    }
    return ans;
}
```

> 📁 Runnable file: `DSA Patterns/DP/Theory/21_LIS_with_BIT.cpp`

### 📊 Coordinate compression

Values can be up to 10^9, but only their order matters. Replace each value by its rank: [3, 1, 4, 1, 5] becomes 1→1, 3→2, 4→3, 5→4, so the array is [2, 1, 3, 1, 4].

➕ LIS with a Fenwick maximum on [3, 1, 4, 1, 5, 2]:

| Value | Query: best over smaller values | dp | Tree after update |
|---|---|---|---|
| 3 | 0 | 1 | best at 3 = 1 |
| 1 | 0 | 1 | best at 1 = 1 |
| 4 | 1 | 2 | best at 4 = 2 |
| 1 | 0 | 1 | no change |
| 5 | 2 | 3 | best at 5 = 3 |
| 2 | 1 | 2 | best at 2 = 2 |

Answer 3, for example 3, 4, 5.

### 👀 Recognising it, and a five-step recipe

Signals: N up to 10^5, an O(N²) recurrence that is correct, and a condition like "smaller than", "between l and r" or "at distance at most k".

1. Write the slow recurrence.
2. Find the condition on j and express it as a range.
3. Compress the values if they are large.
4. Choose the tree: prefix only → Fenwick, general range or range update → segment tree.
5. Process i in order: query first, then insert dp[i].

### ⚡ Reference

| Problem | Structure | Query, update |
|---|---|---|
| LIS | Fenwick max | max over ranks below r, set dp |
| Count increasing subsequences | Fenwick sum | 1 + sum below r, add dp |
| Maximum sum increasing subsequence | Fenwick max | a[i] + max below r |
| Inversions | Fenwick sum | count of larger values seen |
| Longest bitonic subsequence | two Fenwick trees | LIS from both sides, minus 1 |
| Maximum subarray with updates | segment tree with (sum, prefix, suffix, best) | merge nodes |
| Weighted LIS | segment tree max | weight + max below r |

### 🔢 DP with Monotonic Deque — Sliding Window DP

**Problem:** dp[i] = min/max of dp[j] + cost(j, i) for j in [i-k, i-1].

Use a monotonic deque to maintain the optimal j efficiently.

```cpp
// Max sum subarray of length at most k — sliding window DP
int maxSumAtMostK(vector<int>& arr, int k) {
    int n = arr.size();
    // prefix[i] = arr[0] + arr[1] + ... + arr[i-1]
    vector<long long> prefix(n + 1, 0);
    for (int i = 0; i < n; i++) prefix[i + 1] = prefix[i] + arr[i];

    // dp[i] = max prefix[i] - prefix[j] for j in [i-k, i]
    deque<int> dq;  // monotone increasing deque of prefix values (indices)
    long long ans = LLONG_MIN;

    for (int i = 1; i <= n; i++) {
        // Remove indices out of window
        while (!dq.empty() && dq.front() < i - k) dq.pop_front();

        // Best answer using front of deque
        if (!dq.empty())
            ans = max(ans, prefix[i] - prefix[dq.front()]);

        // Maintain increasing deque of prefix values
        while (!dq.empty() && prefix[dq.back()] >= prefix[i]) dq.pop_back();
        dq.push_back(i);
    }
    return (int)ans;
}
```

> 📁 Runnable file: `DSA Patterns/DP/Theory/22_Monotonic_Deque.cpp`

### 🎤 Interview Q&A

**Q1. Why must equal values be handled carefully in LIS with a Fenwick tree?**
For a strictly increasing subsequence I query ranks up to r−1, so elements with the same value cannot extend each other. For a non-decreasing one I query up to r. Because I query before I insert the current element, it can never extend itself. If all elements were inserted sorted by value, equal values would need a second rule, for example processing larger indices first. Most wrong answers come from mixing these two versions.

**Q2. How does the monotonic deque give O(1) per transition?**
For dp[i] = max of dp[j] over the last k positions plus a cost, I keep indices in a deque with decreasing dp values. A new index removes all smaller values from the back, because it is newer and at least as good, so they can never win again. Indices that left the window are removed from the front. The front is always the maximum. Each index enters and leaves at most once, so the total is O(N), which beats the O(N log N) of a heap or segment tree.

**Q3. What does each node store for "maximum subarray sum with updates"?**
It stores four values: the total sum, the best prefix, the best suffix and the best subarray inside. For children L and R: total = L.total + R.total, prefix = max(L.prefix, L.total + R.prefix), suffix = max(R.suffix, R.total + L.suffix), and best = max(L.best, R.best, L.suffix + R.prefix). The last term covers subarrays that cross the middle. An update changes one leaf and recomputes O(log N) nodes. If the subarray must be non-empty, a leaf stores its value in all four fields, so a negative range gives its largest element and not 0.

## 🚀 DP Optimisations

### 🧠 Divide and Conquer Optimisation

**When it applies:** dp[i][j] = min over k of (dp[i-1][k] + cost(k, j)) where the optimal k is monotone — opt(i, j) ≤ opt(i, j+1).

Reduces O(n^2 k) → O(n^2 log n) or O(n k log n) depending on structure.

### 🧠 Knuth's Optimisation

**When it applies:** Interval DP where cost satisfies both:

- Quadrangle inequality: cost(a,c) + cost(b,d) ≤ cost(a,d) + cost(b,c) for a ≤ b ≤ c ≤ d
- Monotonicity: opt[i][j-1] ≤ opt[i][j] ≤ opt[i+1][j] Reduces O(n^3) interval DP to O(n^2).

### 🧠 Convex Hull Trick

**When it applies:** dp[i] = min over j < i of (dp[j] + b[j] \* a[i]) where you can view each j as a line y = b[j] \* x + dp[j].

**Query:** minimum y at x = a[i]. Maintain a lower convex hull of lines.

```cpp
// Convex Hull Trick — lines y = m*x + b, query minimum at x
struct Line {
    long long m, b;
    long long eval(long long x) { return m * x + b; }
};

struct CHT {
    deque<Line> hull;

    bool bad(Line l1, Line l2, Line l3) {
        // l2 is never optimal if intersection of l1,l3 is below l2
        return (__int128)(l3.b - l1.b) * (l1.m - l2.m)
             <= (__int128)(l2.b - l1.b) * (l1.m - l3.m);
    }

    void addLine(long long m, long long b) {
        Line l = {m, b};
        while (hull.size() >= 2 && bad(hull[hull.size()-2], hull[hull.size()-1], l))
            hull.pop_back();
        hull.push_back(l);
    }

    // Query minimum (for monotone x — use pointer trick)
    long long queryMin(long long x) {
        while (hull.size() >= 2 && hull[0].eval(x) >= hull[1].eval(x))
            hull.pop_front();
        return hull[0].eval(x);
    }
};
```

> 📁 Runnable file: `DSA Patterns/DP/Theory/23_Convex_Hull_Trick.cpp`

### 📊 Which optimisation fits?

| Recurrence | Condition | Technique | From → to |
|---|---|---|---|
| dp[i] = min over j of dp[j] + b[j]·x[i] | lines | Convex hull trick / Li Chao tree | O(N²) → O(N) or O(N log N) |
| dp[g][j] = min over k of dp[g−1][k] + cost(k, j) | optimal k never decreases | Divide and conquer | O(G·N²) → O(G·N log N) |
| dp[i][j] = min over k of dp[i][k] + dp[k+1][j] + cost(i, j) | quadrangle inequality, monotone cost | Knuth | O(N³) → O(N²) |
| dp[i] = min/max over a window | window moves right | Monotonic deque | O(N·K) → O(N) |
| dp[i] = sum over a range | — | Prefix sums | O(N·K) → O(N) |
| Linear recurrence, n up to 10^18 | constant coefficients | Matrix exponentiation | O(n) → O(k³ log n) |

### 🎤 Interview Q&A

**Q1. Explain the convex hull trick.**
When a transition has the form dp[i] = min over j of m_j·x_i + c_j, every j is a straight line and I need the lowest line at x_i. Lines that are never the lowest can be removed, and the remaining ones form a hull with sorted slopes. If slopes are added in sorted order, a new line pops the previous one when their intersection makes it useless. If the queries are sorted too, a pointer moves only forward and everything is O(N). With unsorted queries I binary search the hull, and if even the slopes are unsorted I use a Li Chao tree with O(log N) per operation.

**Q2. How do you know that divide and conquer optimisation is allowed?**
The best split opt(j) must be non-decreasing in j. A sufficient condition is that the cost satisfies the quadrangle inequality: cost(a,c) + cost(b,d) ≤ cost(a,d) + cost(b,c) for a ≤ b ≤ c ≤ d. For example, the squared sum of a segment with non-negative numbers satisfies it. Then I compute the middle j by trying all allowed splits, and the left half only needs splits up to opt(mid), the right half from opt(mid). Each level costs O(N), so one layer costs O(N log N). In practice I also compare with the slow version on random tests.

## 🔍 Recognising DP and Choosing the Pattern

### 🔢 How to Identify a DP Problem

**Strong signals:**

- "Maximum / Minimum / Count number of ways" → almost always DP
- "Can you achieve X?" (feasibility) → DP with boolean state
- "Subsequence / substring" → usually 1D or 2D DP on strings
- "Partition into groups" → partition DP
- "Choices at each step affect future choices" → DP (not greedy)
- "Overlapping recursive structure is visible" → add memoisation

**Anti-signals (probably NOT DP):**

- Unique optimal structure with no overlapping subproblems → Greedy
- Problem decomposes into independent subproblems → Divide and Conquer
- Pure graph traversal → BFS/DFS

### 🧭 Trigger Phrase Decision Flowchart

```text
PROBLEM STATEMENT
 │
 ├─ "minimum/maximum cost to reach..."
 │     ├─ Single array?  → LINEAR DP
 │     ├─ 2D grid?       → GRID DP
 │     └─ DAG/graph?     → DAG DP
 │
 ├─ "number of ways to..."
 │     ├─ Digit constraint?     → DIGIT DP
 │     ├─ Subset/selection?     → KNAPSACK DP
 │     └─ Sequence?             → LINEAR DP (counting)
 │
 ├─ "longest subsequence/substring..."
 │     ├─ Two sequences?                    → LCS family (2D Linear DP)
 │     ├─ One sequence, non-contiguous?     → LIS family
 │     └─ One sequence, contiguous?         → KADANE / PREFIX
 │
 ├─ "partition into groups..." or "split array..."
 │     ├─ Cost of each part?    → INTERVAL DP
 │     └─ Equal partition?      → KNAPSACK DP
 │
 ├─ "on a tree, each node has..."
 │     ├─ Standard                          → TREE DP
 │     └─ Answer for every node as root?    → REROOTING
 │
 ├─ "choose a subset of elements..." + n ≤ 20
 │     └─ → BITMASK DP
 │
 ├─ "count integers from L to R satisfying..."
 │     └─ → DIGIT DP
 │
 ├─ "interval [i,j] can be merged/split/removed..."
 │     └─ → INTERVAL DP
 │
 └─ "optimize dp[i] = min/max over j of f(i,j)..."
       ├─ f(i,j) = dp[j] + linear function?    → CHT
       ├─ j in a sliding window?               → DEQUE DP
       └─ j satisfies a range/value condition? → SEGMENT TREE DP
```

### ⚖️ Problems that look similar but differ

#### LIS vs LCS

|  | LIS | LCS |
|---|---|---|
| Input | 1 array | 2 arrays/strings |
| “Subsequence” | ✅ | ✅ |
| “Increasing” | ✅ | ❌ |
| State | dp[i] = LIS ending at i | dp[i][j] = LCS of first i and first j chars |
| Recurrence | dp[i] = max(dp[j]+1) for j<i, a[j]<a[i] | match: dp[i-1][j-1]+1, else max(dp[i-1][j], dp[i][j-1]) |

#### 0/1 knapsack vs unbounded knapsack

|  | 0/1 Knapsack | Unbounded Knapsack |
|---|---|---|
| Each item | At most once | Any number of times |
| Traversal | Reverse (W → weight[i]) | Forward (weight[i] → W) |
| Trigger phrase | “each element used once” | “coins”, “unlimited supply” |

#### Interval DP vs prefix sum DP

|  | Interval DP | Prefix Sum DP |
|---|---|---|
| Key question | “What’s optimal for subarray [i,j]?” | “How do I compute range sums fast?” |
| Dependency | dp[i][j] uses dp[i][k], dp[k+1][j] | dp[i] uses sum of dp[j..i-1] |
| Examples | Burst Balloons, Matrix Chain | Jump Game with K steps, Tiling counts |

#### Bitmask DP vs tree DP

|  | Bitmask DP | Tree DP |
|---|---|---|
| Structure | Elements in a set | Nodes in a tree |
| State | dp[mask][last] | dp[node][state] |
| Traversal | All subsets in order | Post-order DFS |
| n constraint | n ≤ 20 | n ≤ 10^5 |

### 🔢 DP Patterns Summary Table

| Pattern | State Dimensions | Classic Problems |
|---|---|---|
| Linear 1D DP | dp[i] | Fibonacci, House Robber, LIS, Kadane |
| Two-sequence DP | dp[i][j] | LCS, Edit Distance, Wildcard |
| Knapsack | dp[i][w] | 0/1 Knapsack, Coin Change, Subset Sum |
| Interval DP | dp[i][j] (by length) | Matrix Chain, Burst Balloons, Palindrome |
| Tree DP | dp[node][state] | Max Independent Set, Diameter |
| Bitmask DP | dp[mask][i] | TSP, Assignment |
| Grid DP | dp[i][j] | Unique Paths, Min Path Sum |
| Digit DP | dp[pos][tight][...] | Count numbers with property in [L, R] |
| DP on DAG | Topological order | Longest Path in DAG |
| DP + BIT/SegTree | dp[i] + range query | LIS variants, count inversions |

### ⚠️ Critical Pitfalls — The Full List

🔴 Wrong state definition: The state must capture ALL information needed to make future decisions. If you find yourself passing extra parameters to the recurrence that aren't in the state — your state is incomplete.

🔴 Wrong base cases: Missing or wrong base cases silently corrupt all answers. Always explicitly handle empty strings, zero capacity, single elements.

🔴 Wrong fill order: In bottom-up DP, dp[i] must be computed before anything that depends on it. Draw the dependency graph if unsure.

🔴 Integer overflow: DP on counts accumulates fast. Use long long. For combinatorics, take mod at every step.

🔴 Off-by-one in 1-indexed DP: When dp is 1-indexed (dp[1..n] for arr[0..n-1]), always map carefully: dp[i] corresponds to arr[i-1].

🔴 Confusing 0/1 knapsack with unbounded: Reverse vs forward inner loop. Getting this wrong gives wrong answers with no crash.

🔴 Forgetting the identity for "outside range" case: In interval DP, dp[i][i-1] or dp[i][j] where j < i should be 0 (or identity element). Uninitialised values cause wrong answers.

🔴 LIS with non-strict inequality: If you want non-decreasing LIS (≤ instead of <), change lower\_bound to upper\_bound in the O(n log n) version.

🔴 Bitmask overflow with 1 << k: Always write 1LL << k when k ≥ 31.

🔴 Printing the DP path: dp array gives the optimal VALUE, not the optimal CHOICES. To reconstruct the actual solution, you need to either store parent pointers or backtrack through the dp table.

## ⚡ Cheat Sheet

| 🧩 Pattern | 📐 State | ⏱️ Typical Complexity | 📏 n Range |
|---|---|---|---|
| Linear DP | 1D | O(n) or O(n²) | ≤ 10⁶ |
| Interval DP | 2D [i][j] | O(n³) | ≤ 500 |
| Knapsack | 1D or 2D | O(n × W) | W ≤ 10⁴ |
| Grid DP | 2D [r][c] | O(rows × cols) | ≤ 1000 |
| Tree DP | 1D per node | O(n) | ≤ 10⁵ |
| Bitmask DP | 2D [mask][v] | O(2ⁿ × n) | n ≤ 20 |
| Digit DP | 3D [pos][state][tight] | O(digits × states × 10) | N ≤ 10¹⁸ |
| DAG DP | 1D (topo order) | O(V + E) | ≤ 10⁵ |
| Prefix Sum DP | 1D + prefix | O(n) | ≤ 10⁶ |
| CHT / Seg Tree DP | 1D | O(n log n) | ≤ 10⁵ |
| Matrix Exponentiation | k × k matrix | O(k³ log n) | n ≤ 10¹⁸ |
| Knuth / D&C Opt | 2D [layer][j] | O(n²) or O(n log n) | ≤ 10⁴ |

### 🏁 Summary — The Core Mental Model

Dynamic Programming is organised recursion. It converts exponential brute force into polynomial time by ensuring each subproblem is solved exactly once.

**The three things to nail every time:**

- State — what information fully describes a subproblem
- Recurrence — how to build the answer from smaller subproblems
- Order — which subproblems must be ready before others

**The power hierarchy:**

- 1D DP → sequences, single arrays
- 2D DP → two sequences, grids, states with two dimensions
- Interval DP → ranges, splitting problems
- Tree DP → rooted trees, subtree states
- Bitmask DP → small sets, exponential state spaces
- DP + data structures → when transitions need range queries
- DP + optimisation tricks → when O(n^2) or O(n^3) is too slow

Everything in DP — the memoisation table, the bottom-up fill order, the space optimisation trick, the bitmask encoding — is a consequence of one single principle: reuse the answers you've already computed instead of recomputing them.

> 🔑 One-line revisions: **state** = what the future needs; **0/1 backward, unbounded forward**; **intervals by length**; **last operation, not first**; **trees bottom-up, rerooting top-down**; **query before update**; **digit DP = R minus (L−1)**; **smaller side in the mask**.
