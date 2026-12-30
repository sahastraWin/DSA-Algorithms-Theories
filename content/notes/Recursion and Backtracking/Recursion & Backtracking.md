# 📘 Recursion & Backtracking — Complete Theory

> 🎯 After these notes you can design a recursive function from its contract, trace the call stack, write the choose-explore-undo template for any problem, and estimate its cost.

## 🗺️ Roadmap

```mermaid
flowchart LR
  A["Base case + smaller problem"] --> B["Call stack"]
  B --> C["Types of recursion"]
  C --> D["Memoization"]
  C --> E["Backtracking"]
  E --> F["Subsets, permutations"]
  E --> G["N-Queens, Sudoku, mazes"]
  E --> H["Pruning"]
```

## 🧠 1. What IS Recursion, Really?

Recursion is a technique where a function calls itself to solve a smaller version of the same problem, until it reaches a case simple enough to solve directly.

At its core, recursion is about trust and delegation. You trust that your function correctly solves a smaller version of the problem, and you use that result to solve the current version.

```text
factorial(5)
  = 5 × factorial(4)
        = 4 × factorial(3)
              = 3 × factorial(2)
                    = 2 × factorial(1)
                          = 1 × factorial(0)
                                = 1          ← BASE CASE
                          = 1
                    = 2
              = 6
        = 24
  = 120
```

**The single most important idea:** every recursive call must move toward the base case. If it doesn't, you get infinite recursion → stack overflow.

## 🔢 2. The Three Laws of Recursion

Every correct recursive function must satisfy:

### 🔵 Law 1 — Must Have a Base Case

A condition where the function returns directly without calling itself.

```cpp
if (n == 0) return 1;   // BASE CASE — stops recursion
```

### 🔵 Law 2 — Must Move Toward the Base Case

Every recursive call must make the problem smaller/simpler.

```cpp
return n * factorial(n - 1);  // n decreases by 1 each call → reaches 0
```

### 🔵 Law 3 — Must Call Itself

The function must call itself on a smaller subproblem.

```cpp
int factorial(int n) {
    if (n == 0) return 1;             // Law 1: base case
    return n * factorial(n - 1);     // Law 2: moves toward base, Law 3: calls itself
}
```

## 📦 3. The Call Stack — How Recursion Actually Works

Every function call pushes a stack frame onto the call stack. Each frame stores:

- Local variables
- Parameters
- Return address (where to return after this call)

```text
factorial(4) call stack at deepest point:

┌─────────────────────┐  ← top of stack
│ factorial(0): n=0   │  returns 1 ├─────────────────────┤
│ factorial(1): n=1   │  returns 1×1 = 1 ├─────────────────────┤
│ factorial(2): n=2   │  returns 2×1 = 2 ├─────────────────────┤
│ factorial(3): n=3   │  returns 3×2 = 6 ├─────────────────────┤
│ factorial(4): n=4   │  returns 4×6 = 24 └─────────────────────┘  ← bottom of stack (original call)
```

Stack overflow happens when recursion is too deep — the call stack has a fixed size (typically 1-8 MB). For n = 10^5 or more, use iterative solutions or increase stack size.

```cpp
// Recursion depth and corresponding risk:
n = 100       → safe  ✅
n = 10,000    → risky ⚠
n = 100,000   → stack overflow ❌ (use iteration or tail recursion)
```

## ⚡ 4. Types of Recursion

### 🔵 Linear Recursion — One Recursive Call

```cpp
int factorial(int n) {
    if (n == 0) return 1;
    return n * factorial(n - 1);   // exactly ONE recursive call
}
// Time: O(n), Space: O(n) call stack
```

### 🔵 Binary/Multiple Recursion — Multiple Recursive Calls

```cpp
int fibonacci(int n) {
    if (n <= 1) return n;
    return fibonacci(n - 1) + fibonacci(n - 2);  // TWO recursive calls
}
// Time: O(2^n) — exponential (use memoization!)
// Space: O(n) call stack depth
fib(5) call tree:
              fib(5)
           /          \
        fib(4)        fib(3)
       /     \       /     \
    fib(3)  fib(2) fib(2) fib(1)
    /   \   ...    ...
  fib(2) fib(1)
```

Repeated subproblems are visible — fib(3) is computed twice. This is where memoization transforms exponential to linear.

### 🔵 Tail Recursion — Recursive Call is the Last Operation

```cpp
// NOT tail recursive — multiplication happens AFTER the recursive call returns
int factorial(int n) {
    if (n == 0) return 1;
    return n * factorial(n - 1);   // multiplication is the last op
}

// TAIL RECURSIVE — accumulator carries the result
int factTail(int n, int acc = 1) {
    if (n == 0) return acc;
    return factTail(n - 1, n * acc);   // recursive call IS the last op
}
```

**Why tail recursion matters:** Compilers can optimize tail recursive calls into iteration (Tail Call Optimization — TCO), eliminating stack frame overhead. C++ does NOT guarantee TCO, but some compilers apply it with -O2.

### 🔵 Mutual Recursion — Two Functions Calling Each Other

```cpp
bool isEven(int n) {
    if (n == 0) return true;
    return isOdd(n - 1);
}

bool isOdd(int n) {
    if (n == 0) return false;
    return isEven(n - 1);
}
```

### 🔵 Tree Recursion — Branching at Each Level

```cpp
// Generate all subsets — branches into "include" and "exclude"
void subsets(vector<int>& nums, int idx, vector<int>& current,
             vector<vector<int>>& result) {
    if (idx == (int)nums.size()) {
        result.push_back(current);
        return;
    }
    // Branch 1: exclude nums[idx]
    subsets(nums, idx + 1, current, result);

    // Branch 2: include nums[idx]
    current.push_back(nums[idx]);
    subsets(nums, idx + 1, current, result);
    current.pop_back();
}
// Time: O(2^n × n), Space: O(n) call stack + O(2^n × n) result
```

> 📁 Runnable file: `DSA Patterns/Recursion and Backtracking/Theory/01_Types_of_Recursion.cpp`

### 🎤 Interview Q&A

**❓ Does C++ optimise tail recursion?**

Compilers such as GCC and Clang usually turn a tail call into a jump at -O2, so no new frame is created and the stack stays O(1). But the C++ standard does not promise it, and a debug build does not do it. It also fails silently when the call is not really last, for example when a destructor must run after it. So for depths around 10^6 I write a loop. A function like n * factorial(n − 1) is not tail recursive, because the multiplication happens after the call; an accumulator parameter fixes that.

## 🌀 5. Recursion Design — The Three-Step Framework

When designing any recursive function, ask these three questions:

```text
Step 1: WHAT IS THE BASE CASE?
  — Smallest possible input where answer is trivially known
  — Often: empty array, n=0, n=1, single character, etc.

Step 2: WHAT DOES ONE RECURSIVE CALL DO?
  — Assume it works correctly (the "leap of faith")
  — What does factorial(n-1) return? n-1 factorial. Trust it.

Step 3: HOW DO I USE THE RECURSIVE RESULT TO SOLVE CURRENT PROBLEM?
  — Combine: n * factorial(n-1) = n!
  — Return: the combined result
```

```cpp
// Example: Find maximum in array using recursion

// Step 1: Base case — single element, it's the max
// Step 2: maxArr(arr, n-1) gives max of first n-1 elements
// Step 3: max(arr[n-1], maxArr(arr, n-1)) gives max of all n

int maxArr(vector<int>& arr, int n) {
    if (n == 1) return arr[0];                         // Step 1
    int subMax = maxArr(arr, n - 1);                   // Step 2
    return max(arr[n - 1], subMax);                    // Step 3
}
```

> 📁 Runnable file: `DSA Patterns/Recursion and Backtracking/Theory/02_Max_of_Array.cpp`

## 🧮 6. Classic Recursion Problems

### 🔵 Power Function — Fast Exponentiation

```cpp
// Naive: O(n) multiplications
long long powerNaive(long long base, int exp) {
    if (exp == 0) return 1;
    return base * powerNaive(base, exp - 1);
}

// Fast: O(log n) using divide and conquer
long long power(long long base, int exp, long long mod) {
    if (exp == 0) return 1;

    if (exp % 2 == 0) {
        long long half = power(base, exp / 2, mod);
        return (half * half) % mod;          // even: base^n = (base^(n/2))^2
    } else {
        return (base * power(base, exp - 1, mod)) % mod;
// odd: base^n = base × base^(n-1)
    }
}
// Time: O(log n)  Space: O(log n)
```

### 🔵 Tower of Hanoi

```cpp
void hanoi(int n, char from, char to, char aux) {
    if (n == 0) return;                           // base: no disks to move

    hanoi(n - 1, from, aux, to);                 // move n-1 disks to auxiliary
    cout << "Move disk " << n << " from " << from << " to " << to << "\n";
    hanoi(n - 1, aux, to, from);                 // move n-1 disks from aux to destination
}
// hanoi(3, 'A', 'C', 'B')
// Total moves = 2^n - 1
// Time: O(2^n)
```

Recursion tree for n=3:

```text
hanoi(3, A→C):
  hanoi(2, A→B):     ← move top 2 disks to B
    hanoi(1, A→C)
    move disk 2: A→B
    hanoi(1, C→B)
  move disk 3: A→C   ← move largest disk
  hanoi(2, B→C):     ← move top 2 from B to C
    ...
```

### 🔵 Merge Sort — Recursion + Divide and Conquer

```cpp
void merge(vector<int>& arr, int lo, int mid, int hi) {
    vector<int> temp;
    int i = lo, j = mid + 1;

    while (i <= mid && j <= hi) {
        if (arr[i] <= arr[j]) temp.push_back(arr[i++]);
        else                   temp.push_back(arr[j++]);
    }
    while (i <= mid) temp.push_back(arr[i++]);
    while (j <= hi)  temp.push_back(arr[j++]);

    for (int k = lo; k <= hi; k++)
        arr[k] = temp[k - lo];
}

void mergeSort(vector<int>& arr, int lo, int hi) {
    if (lo >= hi) return;                         // base case: 0 or 1 element

    int mid = lo + (hi - lo) / 2;
    mergeSort(arr, lo, mid);                      // sort left half
    mergeSort(arr, mid + 1, hi);                  // sort right half
    merge(arr, lo, mid, hi);                      // merge sorted halves
}
// Time: O(n log n), Space: O(n) merge + O(log n) stack
```

### 🔵 Binary Search — Recursive Version

```cpp
int binarySearch(vector<int>& arr, int target, int lo, int hi) {
    if (lo > hi) return -1;                       // base: search space empty

    int mid = lo + (hi - lo) / 2;
    if (arr[mid] == target) return mid;
    if (arr[mid] < target) return binarySearch(arr, target, mid + 1, hi);
    return binarySearch(arr, target, lo, mid - 1);
}
// Time: O(log n), Space: O(log n) stack
```

### 🔵 Flood Fill

```cpp
void floodFill(vector<vector<int>>& image, int r, int c,
               int oldColor, int newColor) {
    int rows = image.size(), cols = image[0].size();

    // Base cases
    if (r < 0 || r >= rows || c < 0 || c >= cols) return;  // out of bounds
    if (image[r][c] != oldColor) return;                    // wrong color
    if (image[r][c] == newColor) return;                    // already filled

    image[r][c] = newColor;                                 // fill current cell

    floodFill(image, r + 1, c, oldColor, newColor);
    floodFill(image, r - 1, c, oldColor, newColor);
    floodFill(image, r, c + 1, oldColor, newColor);
    floodFill(image, r, c - 1, oldColor, newColor);
}
// Time: O(rows × cols), Space: O(rows × cols) stack in worst case
```

> 📁 Runnable file: `DSA Patterns/Recursion and Backtracking/Theory/03_Classic_Recursion.cpp`

## 🔑 7. Memoization — Recursion + Caching

When recursion recomputes the same subproblems, memoization stores results to avoid redundant work.

```cpp
// Fibonacci with memoization
unordered_map<int, long long> memo;

long long fib(int n) {
    if (n <= 1) return n;
    if (memo.count(n)) return memo[n];     // return cached result
    memo[n] = fib(n - 1) + fib(n - 2);   // compute and cache
    return memo[n];
}
// Time: O(n) — each subproblem computed once
// Space: O(n) memo + O(n) stack

// Cleaner with vector memo:
vector<long long> dp(100, -1);

long long fibMemo(int n) {
    if (n <= 1) return n;
    if (dp[n] != -1) return dp[n];
    return dp[n] = fibMemo(n-1) + fibMemo(n-2);
}
```

**Memoization vs DP:**

```text
Memoization (Top-Down):  Start from answer, recurse down, cache on the way back up
DP (Bottom-Up):          Start from base cases, build up to answer iteratively
Both give same time complexity but memoization uses call stack space
```

> 📁 Runnable file: `DSA Patterns/Recursion and Backtracking/Theory/04_Memoization.cpp`

## 🎭 8. What IS Backtracking, Really?

Backtracking is recursion with the ability to undo choices. When you make a choice and later discover it doesn't lead to a valid solution, you undo that choice (backtrack) and try the next option.

**Mental model:** Imagine navigating a maze. At each fork, you choose a direction. If you hit a dead end, you retrace your steps (backtrack) to the last fork and try another direction.

```text
State space tree for generating subsets of [1, 2, 3]:

                    []
              /           \
           [1]             []
          /    \          /    \
       [1,2]  [1]      [2]     []
       /  \   / \     /  \    /  \
   [1,2,3][1,2][1,3][1] [2,3][2] [3] []
```

Every node is a state. Every edge is a choice. Backtracking explores this tree, pruning branches that can't lead to a valid solution.

## 🔢 9. The Backtracking Template

This is the universal template. Every backtracking problem fits this structure.

```cpp
void backtrack(/* state parameters */) {
    // ─────────────────────────────────────────────
    // BASE CASE: reached a complete solution
    // ─────────────────────────────────────────────
    if (isSolution()) {
        result.push_back(current);   // record solution
        return;
    }

    // ─────────────────────────────────────────────
    // PRUNING: early termination if state is invalid
    // ─────────────────────────────────────────────
    if (isInvalid()) return;

    // ─────────────────────────────────────────────
    // EXPLORE: try each possible next choice
    // ─────────────────────────────────────────────
    for (each possible choice) {
        // 1. MAKE the choice
        makeChoice(choice);

        // 2. RECURSE with the choice made
        backtrack(/* updated state */);

        // 3. UNDO the choice (backtrack)
        undoChoice(choice);
    }
}
```

The three operations — make, recurse, undo — are the heartbeat of every backtracking algorithm.

### 📊 Diagram

➕ Every backtracking problem walks a decision tree and undoes the choice on the way back:

```mermaid
flowchart TD
  A["state"] --> B{"complete?"}
  B -->|"yes"| C["save a copy"]
  B -->|"no"| D["for each valid choice"]
  D --> E["choose"]
  E --> F["recurse"]
  F --> G["undo"]
  G --> D
```

### 🎤 Interview Q&A

**❓ Why must every choice be undone, and when is the undo not needed?**

All branches share the same board, path or visited array. When a branch returns, the next branch must start from the state its parent had, otherwise it sees choices that were never made on its path. The undo is not needed if the state is passed by value, because each call has its own copy, as with a string parameter in Rat in a Maze. That is simpler but copies O(N) data per call. The same reason explains a common bug: saving a reference to the path in the result. It must be copied, because the path keeps changing.

## 🧩 10. Subsets — The Foundational Backtracking Problem

**Problem:** Generate all subsets of an array with distinct integers.

```cpp
void backtrack(vector<int>& nums, int start,
               vector<int>& current, vector<vector<int>>& result) {
    result.push_back(current);   // every state is a valid subset (including empty)

    for (int i = start; i < (int)nums.size(); i++) {
        current.push_back(nums[i]);              // MAKE choice: include nums[i]
        backtrack(nums, i + 1, current, result); // RECURSE
        current.pop_back();                      // UNDO choice
    }
}

vector<vector<int>> subsets(vector<int>& nums) {
    vector<vector<int>> result;
    vector<int> current;
    backtrack(nums, 0, current, result);
    return result;
}
// nums = [1,2,3] → [[], [1], [1,2], [1,2,3], [1,3], [2], [2,3], [3]]
// Total: 2^n subsets
```

**State space tree:**

```text
backtrack(start=0, current=[])  → add []
  Include 1: backtrack(start=1, current=[1]) → add [1]
    Include 2: backtrack(start=2, current=[1,2]) → add [1,2]
      Include 3: backtrack(start=3, current=[1,2,3]) → add [1,2,3]
      ← undo 3
    ← undo 2
    Include 3: backtrack(start=3, current=[1,3]) → add [1,3]
    ← undo 3
  ← undo 1
  Include 2: backtrack(start=2, current=[2]) → add [2]
    ...
```

> 📁 Runnable file: `DSA Patterns/Recursion and Backtracking/Theory/05_Subsets.cpp`

## 🔤 11. Permutations — Swapping Backtracking

**Problem:** Generate all permutations of distinct integers.

```cpp
void backtrack(vector<int>& nums, int start, vector<vector<int>>& result) {
    if (start == (int)nums.size()) {
        result.push_back(nums);              // full permutation found
        return;
    }

    for (int i = start; i < (int)nums.size(); i++) {
        swap(nums[start], nums[i]);          // MAKE: place nums[i] at position start
        backtrack(nums, start + 1, result);  // RECURSE: fix next position
        swap(nums[start], nums[i]);          // UNDO: restore original order
    }
}

vector<vector<int>> permute(vector<int>& nums) {
    vector<vector<int>> result;
    backtrack(nums, 0, result);
    return result;
}
// nums = [1,2,3] → [[1,2,3],[1,3,2],[2,1,3],[2,3,1],[3,2,1],[3,1,2]]
// Total: n! permutations
```

Alternative — using visited array:

```cpp
void backtrack(vector<int>& nums, vector<bool>& used,
               vector<int>& current, vector<vector<int>>& result) {
    if (current.size() == nums.size()) {
        result.push_back(current);
        return;
    }

    for (int i = 0; i < (int)nums.size(); i++) {
        if (used[i]) continue;              // skip already used

        used[i] = true;                     // MAKE
        current.push_back(nums[i]);
        backtrack(nums, used, current, result);  // RECURSE
        current.pop_back();                 // UNDO
        used[i] = false;
    }
}
```

> 📁 Runnable file: `DSA Patterns/Recursion and Backtracking/Theory/06_Permutations.cpp`

## 🔢 12. Combinations — Constrained Selection

**Problem:** Generate all combinations of k numbers from 1 to n.

```cpp
void backtrack(int start, int n, int k,
               vector<int>& current, vector<vector<int>>& result) {
    if ((int)current.size() == k) {
        result.push_back(current);          // valid combination found
        return;
    }

    // PRUNING: remaining elements not enough to fill k spots
    int remaining = k - (int)current.size();
    if (n - start + 1 < remaining) return; // ← KEY PRUNING

    for (int i = start; i <= n; i++) {
        current.push_back(i);              // MAKE
        backtrack(i + 1, n, k, current, result);  // RECURSE
        current.pop_back();                // UNDO
    }
}

vector<vector<int>> combine(int n, int k) {
    vector<vector<int>> result;
    vector<int> current;
    backtrack(1, n, k, current, result);
    return result;
}
// n=4, k=2 → [[1,2],[1,3],[1,4],[2,3],[2,4],[3,4]]
```

**Pruning analysis:**

```text
Without pruning: explore all starting points up to n
With pruning:    if need 2 more elements and only 1 left, stop early

n=10, k=5, at position 8:
  Without: try 8,9,10 (all fail since can't get 5 elements from {8,9,10})
  With: (10 - 8 + 1 = 3) < (5 - 2 = 3)? No, 3 = 3, proceed.
  at position 9: (10 - 9 + 1 = 2) < (5 - 2 = 3)? Yes → PRUNE ✅
```

> 📁 Runnable file: `DSA Patterns/Recursion and Backtracking/Theory/07_Combinations.cpp`

## 👑 13. N-Queens — The Classic Backtracking Problem

**Problem:** Place n queens on an n×n chessboard so no two queens attack each other.

```cpp
bool isSafe(vector<string>& board, int row, int col, int n) {
    // Check column
    for (int r = 0; r < row; r++)
        if (board[r][col] == 'Q') return false;

    // Check upper-left diagonal
    for (int r = row - 1, c = col - 1; r >= 0 && c >= 0; r--, c--)
        if (board[r][c] == 'Q') return false;

    // Check upper-right diagonal
    for (int r = row - 1, c = col + 1; r >= 0 && c < n; r--, c++)
        if (board[r][c] == 'Q') return false;

    return true;
}

void backtrack(vector<string>& board, int row, int n,
               vector<vector<string>>& result) {
    if (row == n) {
        result.push_back(board);             // all queens placed!
        return;
    }

    for (int col = 0; col < n; col++) {
        if (isSafe(board, row, col, n)) {
            board[row][col] = 'Q';           // MAKE: place queen
            backtrack(board, row + 1, n, result);  // RECURSE: next row
            board[row][col] = '.';           // UNDO: remove queen
        }
    }
}

vector<vector<string>> solveNQueens(int n) {
    vector<vector<string>> result;
    vector<string> board(n, string(n, '.'));
    backtrack(board, 0, n, result);
    return result;
}
// n=4 → 2 solutions
```

Optimized N-Queens — O(1) column and diagonal checks:

```cpp
void backtrackFast(int row, int n,
                   vector<bool>& cols, vector<bool>& diag1, vector<bool>& diag2,
                   vector<int>& placement, vector<vector<string>>& result) {
    if (row == n) {
        // Build board from placement
        vector<string> board(n, string(n, '.'));
        for (int r = 0; r < n; r++)
            board[r][placement[r]] = 'Q';
        result.push_back(board);
        return;
    }

    for (int col = 0; col < n; col++) {
        int d1 = row - col + n;   // diagonal identifier (top-left to bottom-right)
        int d2 = row + col;       // anti-diagonal identifier

        if (cols[col] || diag1[d1] || diag2[d2]) continue;  // PRUNE

        cols[col] = diag1[d1] = diag2[d2] = true;           // MAKE
        placement[row] = col;
        backtrackFast(row + 1, n, cols, diag1, diag2, placement, result);  // RECURSE
        cols[col] = diag1[d1] = diag2[d2] = false;          // UNDO
    }
}
// Time: O(n!) worst case, O(1) per validity check
```

> 📁 Runnable file: `DSA Patterns/Recursion and Backtracking/Theory/08_N_Queens.cpp`

### 🎤 Interview Q&A

**❓ How do you make N-Queens fast?**

Place one queen per row, so rows never conflict. Keep three boolean arrays: columns, diagonals with constant row − col, and diagonals with constant row + col. Then the safety test is O(1) in place of O(N). With three bitmasks the free columns of a row are computed at once and the loop visits only valid positions with free & −free. Mirror symmetry halves the work for counting. The search is still exponential, about N! in the upper bound, but N = 12 to 15 becomes easy.

## 🧩 14. Sudoku Solver

```cpp
bool isValid(vector<vector<char>>& board, int row, int col, char num) {
    // Check row
    for (int c = 0; c < 9; c++)
        if (board[row][c] == num) return false;

    // Check column
    for (int r = 0; r < 9; r++)
        if (board[r][col] == num) return false;

    // Check 3×3 box
    int boxRow = (row / 3) * 3;
    int boxCol = (col / 3) * 3;
    for (int r = boxRow; r < boxRow + 3; r++)
        for (int c = boxCol; c < boxCol + 3; c++)
            if (board[r][c] == num) return false;

    return true;
}

bool solveSudoku(vector<vector<char>>& board) {
    for (int row = 0; row < 9; row++) {
        for (int col = 0; col < 9; col++) {
            if (board[row][col] != '.') continue;  // already filled

            for (char num = '1'; num <= '9'; num++) {
                if (isValid(board, row, col, num)) {
                    board[row][col] = num;               // MAKE

                    if (solveSudoku(board)) return true; // RECURSE

                    board[row][col] = '.';               // UNDO
                }
            }

            return false;  // no valid number fits → backtrack
        }
    }

    return true;   // all cells filled — puzzle solved!
}
```

> 📁 Runnable file: `DSA Patterns/Recursion and Backtracking/Theory/09_Sudoku_Solver.cpp`

## 🔡 15. Word Search in Grid

```cpp
bool dfs(vector<vector<char>>& board, string& word, int idx,
         int r, int c) {
    if (idx == (int)word.size()) return true;    // all characters matched

    int rows = board.size(), cols = board[0].size();
    if (r < 0 || r >= rows || c < 0 || c >= cols) return false;
    if (board[r][c] != word[idx]) return false;
    if (board[r][c] == '#') return false;        // visited

    board[r][c] = '#';                           // MAKE: mark visited

    int dr[] = {0, 0, 1, -1};
    int dc[] = {1, -1, 0, 0};
    bool found = false;

    for (int d = 0; d < 4; d++)
        if (dfs(board, word, idx + 1, r + dr[d], c + dc[d])) {
            found = true;
            break;
        }

    board[r][c] = word[idx];                     // UNDO: restore cell

    return found;
}

bool exist(vector<vector<char>>& board, string word) {
    int rows = board.size(), cols = board[0].size();

    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            if (dfs(board, word, 0, r, c)) return true;

    return false;
}
```

> 📁 Runnable file: `DSA Patterns/Recursion and Backtracking/Theory/10_Word_Search.cpp`

## 🔢 16. Combination Sum — Reuse Elements

```cpp
void backtrack(vector<int>& candidates, int target, int start,
               vector<int>& current, vector<vector<int>>& result) {
    if (target == 0) {
        result.push_back(current);   // found valid combination
        return;
    }

    for (int i = start; i < (int)candidates.size(); i++) {
        if (candidates[i] > target) break;   // PRUNE (sorted array)

        current.push_back(candidates[i]);    // MAKE
        backtrack(candidates, target - candidates[i],
                  i, current, result);       // RECURSE (i not i+1 — can reuse!)
        current.pop_back();                  // UNDO
    }
}

vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
    sort(candidates.begin(), candidates.end());
    vector<vector<int>> result;
    vector<int> current;
    backtrack(candidates, target, 0, current, result);
    return result;
}
// candidates=[2,3,6,7], target=7 → [[2,2,3],[7]]
```

> 📁 Runnable file: `DSA Patterns/Recursion and Backtracking/Theory/11_Combination_Sum.cpp`

## 📝 17. Palindrome Partitioning

```cpp
bool isPalin(string& s, int lo, int hi) {
    while (lo < hi)
        if (s[lo++] != s[hi--]) return false;
    return true;
}

void backtrack(string& s, int start,
               vector<string>& current, vector<vector<string>>& result) {
    if (start == (int)s.size()) {
        result.push_back(current);   // all characters partitioned
        return;
    }

    for (int end = start; end < (int)s.size(); end++) {
        if (isPalin(s, start, end)) {            // PRUNE: only try palindromes
            current.push_back(s.substr(start, end - start + 1));  // MAKE
            backtrack(s, end + 1, current, result);
// RECURSE
            current.pop_back();
// UNDO
        }
    }
}

vector<vector<string>> partition(string s) {
    vector<vector<string>> result;
    vector<string> current;
    backtrack(s, 0, current, result);
    return result;
}
// s="aab" → [["a","a","b"],["aa","b"]]
```

> 📁 Runnable file: `DSA Patterns/Recursion and Backtracking/Theory/12_Palindrome_Partitioning.cpp`

## 🎯 18. Rat in a Maze — Path Finding

```cpp
void backtrack(vector<vector<int>>& maze, int r, int c, int n,
               string path, vector<string>& result,
               vector<vector<bool>>& visited) {
    if (r == n - 1 && c == n - 1) {
        result.push_back(path);   // reached destination
        return;
    }

    // Direction arrays: Down, Left, Right, Up
    int dr[] = {1, 0, 0, -1};
    int dc[] = {0, -1, 1, 0};
    char dir[] = {'D', 'L', 'R', 'U'};

    for (int d = 0; d < 4; d++) {
        int nr = r + dr[d], nc = c + dc[d];

        if (nr >= 0 && nr < n && nc >= 0 && nc < n
            && maze[nr][nc] == 1 && !visited[nr][nc]) {

            visited[nr][nc] = true;                              // MAKE
            backtrack(maze, nr, nc, n, path + dir[d],
                      result, visited);                          // RECURSE
            visited[nr][nc] = false;                             // UNDO
        }
    }
}
```

> 📁 Runnable file: `DSA Patterns/Recursion and Backtracking/Theory/13_Rat_in_a_Maze.cpp`

## 🔍 19. Pruning — The Art of Making Backtracking Fast

Pruning is what separates efficient backtracking from brute force. It's the early termination of branches that provably cannot lead to a valid solution.

### 🔵 Types of Pruning

**Validity Pruning:** Check if current partial solution is already invalid.

```cpp
// In N-Queens: if placing a queen attacks another, prune immediately
if (!isSafe(board, row, col, n)) continue;
```

**Feasibility Pruning:** Check if it's still possible to complete a solution.

```cpp
// In combination sum: if current sum already exceeds target, prune
if (candidates[i] > target) break;
```

**Duplicate Pruning:** Skip duplicate choices to avoid duplicate results.

```cpp
// In subsets with duplicates: skip same element at same recursion level
sort(nums.begin(), nums.end());  // must sort first
for (int i = start; i < n; i++) {
    if (i > start && nums[i] == nums[i-1]) continue;  // skip duplicate
    // ...
}
```

**Symmetry Pruning:** Avoid exploring symmetric states.

```cpp
// In N-Queens for counting: if n is even, count for first n/2 columns
// and multiply by 2 (left-right symmetry)
```

### 🔵 Subsets with Duplicates — Duplicate Pruning

```cpp
void backtrack(vector<int>& nums, int start,
               vector<int>& current, vector<vector<int>>& result) {
    result.push_back(current);

    for (int i = start; i < (int)nums.size(); i++) {
        // DUPLICATE PRUNING: skip same value at same level
        if (i > start && nums[i] == nums[i - 1]) continue;

        current.push_back(nums[i]);
        backtrack(nums, i + 1, current, result);
        current.pop_back();
    }
}

vector<vector<int>> subsetsWithDup(vector<int>& nums) {
    sort(nums.begin(), nums.end());  // MUST sort first
    vector<vector<int>> result;
    vector<int> current;
    backtrack(nums, 0, current, result);
    return result;
}
// nums=[1,2,2] → [[],[1],[1,2],[1,2,2],[2],[2,2]]
```

### 🔵 Permutations with Duplicates

```cpp
void backtrack(vector<int>& nums, vector<bool>& used,
               vector<int>& current, vector<vector<int>>& result) {
    if (current.size() == nums.size()) {
        result.push_back(current);
        return;
    }

    for (int i = 0; i < (int)nums.size(); i++) {
        if (used[i]) continue;

        // DUPLICATE PRUNING:
        // If nums[i] == nums[i-1] and nums[i-1] NOT used,
        // then nums[i] would create a duplicate permutation
        if (i > 0 && nums[i] == nums[i-1] && !used[i-1]) continue;

        used[i] = true;
        current.push_back(nums[i]);
        backtrack(nums, used, current, result);
        current.pop_back();
        used[i] = false;
    }
}

vector<vector<int>> permuteUnique(vector<int>& nums) {
    sort(nums.begin(), nums.end());
    vector<vector<int>> result;
    vector<bool> used(nums.size(), false);
    vector<int> current;
    backtrack(nums, used, current, result);
    return result;
}
// nums=[1,1,2] → [[1,1,2],[1,2,1],[2,1,1]]
```

> 📁 Runnable file: `DSA Patterns/Recursion and Backtracking/Theory/14_Pruning_Duplicates.cpp`

### 🎤 Interview Q&A

**❓ How do you avoid duplicate subsets when the input has repeated values?**

Sort the array, then at each level of the recursion skip a value equal to the previous one if it is not the first candidate at that level: i > start and nums[i] == nums[i−1]. At one level we decide which value comes next, and using the same value twice would create the same subtree twice. The same value may still be used deeper, which is why the test uses start and not 0. For permutations the rule is similar: skip nums[i] if its equal left neighbour is not used, which fixes the order among equal values.

## 🌿 20. Letter Combinations of Phone Number

```cpp
void backtrack(string& digits, int idx, string& current,
               vector<string>& result, vector<string>& phoneMap) {
    if (idx == (int)digits.size()) {
        result.push_back(current);
        return;
    }

    string letters = phoneMap[digits[idx] - '0'];
    for (char c : letters) {
        current += c;                                    // MAKE
        backtrack(digits, idx + 1, current, result, phoneMap);
// RECURSE
        current.pop_back();                              // UNDO
    }
}

vector<string> letterCombinations(string digits) {
    if (digits.empty()) return {};

    vector<string> phoneMap = {
        "", "", "abc", "def", "ghi", "jkl",
        "mno", "pqrs", "tuv", "wxyz"
    };

    vector<string> result;
    string current = "";
    backtrack(digits, 0, current, result, phoneMap);
    return result;
}
// digits="23" → ["ad","ae","af","bd","be","bf","cd","ce","cf"]
```

> 📁 Runnable file: `DSA Patterns/Recursion and Backtracking/Theory/15_Phone_Letter_Combinations.cpp`

## 🔴 21. Edge Cases and Common Pitfalls

🔴 Missing base case — infinite recursion:

```cpp
// WRONG — no base case:
int factorial(int n) {
    return n * factorial(n - 1);  // runs forever → stack overflow
}

// CORRECT:
int factorial(int n) {
    if (n <= 0) return 1;         // base case
    return n * factorial(n - 1);
}
```

🔴 Not undoing the choice — corrupted state:

```cpp
// WRONG — not undoing:
void backtrack(...) {
    current.push_back(x);
    backtrack(...);
    // missing: current.pop_back() → next iteration uses corrupted current
}

// CORRECT:
void backtrack(...) {
    current.push_back(x);    // MAKE
    backtrack(...);           // RECURSE
    current.pop_back();       // UNDO — ALWAYS pair push with pop
}
```

🔴 Forgetting to sort before duplicate pruning:

```cpp
// WRONG — unsorted, pruning condition `nums[i] == nums[i-1]` is meaningless:
vector<int> nums = {2, 1, 1};
// Without sort: [2,1,1] — duplicates aren't adjacent, pruning fails

// CORRECT:
sort(nums.begin(), nums.end());  // [1,1,2] — duplicates adjacent, pruning works
```

🔴 Using global state without restoring:

```cpp
// WRONG — modifying global without undoing:
bool visited[100];
void backtrack(int node) {
    visited[node] = true;
    for (int nb : adj[node]) backtrack(nb);
    // missing: visited[node] = false → next path can't revisit node
}

// CORRECT:
void backtrack(int node) {
    visited[node] = true;
    for (int nb : adj[node]) if (!visited[nb]) backtrack(nb);
    visited[node] = false;    // UNDO
}
```

🔴 Using i vs start in combination vs permutation:

```cpp
// Combinations (no reuse, maintain order): start from i+1
backtrack(nums, i + 1, current, result);

// Permutations (no reuse, any order): use visited array, start from 0
backtrack(nums, used, current, result);

// Combination sum (reuse allowed): start from i (not i+1) backtrack(candidates, target - candidates[i], i, current, result);
```

🔴 Modifying the result vector incorrectly:

```cpp
// WRONG — pushing reference that gets modified:
result.push_back(current);  // if current is a reference to a vector
                             // that gets modified later, result is corrupted

// CORRECT — current is a local vector, pushing by value is fine:
result.push_back(current);  // copies current at this moment ✅
```

## 📐 22. Complexity Analysis

| Problem | Time | Space | Notes |
|---|---|---|---|
| Subsets | O(2^n × n) | O(n) | n choices at each of n levels |
| Permutations | O(n! × n) | O(n) | n! results each of length n |
| Combinations C(n,k) | O(C(n,k) × k) | O(k) | k depth, C(n,k) leaves |
| N-Queens | O(n!) | O(n) | n choices at row 1, n- 1 at row 2... |
| Sudoku | O(9^81) worst | O(81) | 81 cells, 9 choices each |
| Combination Sum | O(n^(T/M)) | O(T/M) | T=target, M=min element |
| Word Search | O(4^L × R×C) | O(L) | L=word length, start from each cell |
| Palindrome Partition | O(2^n × n) | O(n) | each position: cut or not |

### 🎤 Interview Q&A

**❓ How do you estimate the time of a backtracking solution?**

Count the leaves of the decision tree and multiply by the work per leaf, and check that inner nodes do not dominate. Subsets have 2^N leaves and O(N) copying, so O(N·2^N). Permutations give O(N·N!). Combinations give O(K·C(N, K)). In general it is branching factor to the power of the depth. Pruning rarely changes the worst case, but it changes the practical time a lot, so I state the bound and then say what is pruned.

## 🎓 23. Questions You Should Answer Cold

**❓ What is the difference between base case and pruning?**

Base case is a VALID termination — you've reached a complete solution or exhausted the search space legitimately. Pruning is EARLY termination — you've determined the current branch cannot possibly lead to a valid solution, so you stop exploring it. Base case = "I'm done." Pruning = "This is hopeless, stop."

**❓ Why must you sort before duplicate pruning in subsets/permutations?**

The condition nums[i] == nums[i-1] only works if duplicates are adjacent. Without sorting, equal elements might not be adjacent and the condition fails, allowing duplicate results. Sorting guarantees all equal elements are grouped together.

**❓ What is the time complexity of generating all subsets?**

O(2^n × n). There are 2^n subsets, each of average length n/2, copying each to the result takes O(n) time. Total: O(2^n × n).

**❓ How do you choose between i and start in the recursion parameter?**

Use i + 1 for combinations where order doesn't matter and each element used at most once. Use i (same index) when elements can be reused (combination sum). Use a visited array starting from index 0 for permutations where order matters and each element used once.

**❓ What makes backtracking different from brute force?**

Brute force generates ALL possible candidates then filters. Backtracking builds candidates incrementally and abandons a candidate (backtracks) as soon as it determines the candidate cannot lead to a valid solution. The pruning in backtracking makes it dramatically faster — it explores a subtree of the brute force space.

**❓ Can backtracking solve problems that DP solves? Which is better?**

Both can solve optimization and enumeration problems on overlapping subproblems, but differently. Backtracking explores the search space and is better for enumeration (find ALL solutions) and constraint satisfaction (N-Queens, Sudoku). DP is better for optimization (find ONE optimal solution) with overlapping subproblems. Backtracking has exponential worst case; DP is typically polynomial.

## 🆚 24. Recursion vs Backtracking — The Complete Difference

This is the most important conceptual distinction in this entire document. Read carefully.

### 🔵 Fundamental Nature

```text
RECURSION:
  A programming technique where a function calls itself.
  It's a GENERAL CONCEPT — a way of defining a function.
  All backtracking uses recursion, but not all recursion is backtracking.

BACKTRACKING:
  A problem-solving strategy that uses recursion to explore choices,
  undoing choices when they don't lead to a solution.
  It's a SPECIFIC ALGORITHM PARADIGM built ON TOP of recursion.
```

### 🔵 The Undo Operation — The Critical Difference

```text
RECURSION (pure):
  Makes a choice and moves forward.
  NEVER explicitly undoes the choice.
  The "undo" is implicit — local variables naturally go out of scope
  when the function returns.

  int factorial(int n) {
      return n * factorial(n - 1);   // no explicit undo needed
  }

BACKTRACKING:
  Makes a choice, explores consequences, then EXPLICITLY UNDOES the choice
  to try the next option at the same decision point.

  void backtrack(...) {
      current.push_back(x);    // MAKE choice
      backtrack(...);           // EXPLORE consequences
      current.pop_back();       // UNDO choice ← THIS IS THE HALLMARK
  }
```

### 🔵 Goal

```text
RECURSION:
  Compute a single answer by breaking problem into subproblems.
  Examples: factorial, fibonacci, merge sort, binary search.
  → Returns ONE result.

BACKTRACKING:
  Find ALL valid solutions (or one solution) by exploring ALL choices
  and pruning invalid paths.
  Examples: N-Queens, subsets, permutations, Sudoku.
  → May return MANY results (all valid configurations).
```

### 🔵 State Management

```text
RECURSION:
  State is naturally managed through function parameters and return values.
  No global/shared mutable state needed.

  int mergeSort(arr, lo, hi):
      → parameters define the subproblem
      → return value carries the result

BACKTRACKING:
  Maintains SHARED MUTABLE STATE (current path, board, visited array)
  that is EXPLICITLY MODIFIED and RESTORED at each step.

  void backtrack(board, row, col):
      board[row][col] = 'Q'    ← mutate shared state
      backtrack(board, ...)
      board[row][col] = '.'    ← restore shared state
```

### 🔵 Search Space

```text
RECURSION (pure):
  Solves ONE path through the problem.
  Like finding your way through a maze by always going forward.
  One answer at the end.

BACKTRACKING:
  Explores the ENTIRE search space (with pruning).
  Like exploring ALL paths through a maze — finds EVERY exit.
  Or finds that no exit exists.
```

### 🔵 Pruning

```text
RECURSION (pure):
  No pruning — must reach base case.
  Guaranteed to terminate if base case is reachable.

BACKTRACKING:
  PRUNING is essential — early termination when current
  partial solution cannot lead to a valid complete solution.
  Without pruning, backtracking degenerates to brute force.
```

### 🔵 Side-by-Side Comparison

```cpp
// PURE RECURSION — no explicit undo, computes one answer
int sum(vector<int>& arr, int n) {
    if (n == 0) return 0;
    return arr[n-1] + sum(arr, n-1);  // no choice to undo
}

// BACKTRACKING — explicit undo, explores all possibilities
void findSubsets(vector<int>& nums, int start,
                 vector<int>& current, vector<vector<int>>& result) {
    result.push_back(current);    // record current state

    for (int i = start; i < nums.size(); i++) {
        current.push_back(nums[i]);              // MAKE choice
        findSubsets(nums, i+1, current, result); // RECURSE
        current.pop_back();                      // UNDO choice ← backtracking
    }
}
```

### 🔵 Complete Comparison Table

| Property | Recursion | Backtracking |
|---|---|---|
| Definition | Function calling itself | Recursion + explicit undo |
| Purpose | Compute single result | Explore all valid solutions |
| Choice making | One path forward | Try all choices at each step |
| Undo operation | Implicit (scope ends) | Explicit (pop, unmark, restore) |
| State mutation | Usually none | Always — mutate and restore |
| Pruning | Rarely | Always — core efficiency tool |
| Output | Single value/result | Collection of all valid solutions |
| Examples | Factorial, merge sort, fib | N-Queens, subsets, permutations |
| When complete | Base case reached | When full solution built |
| When to stop early | Base case not reachable | Invalid partial solution detected |
| Paradigm | Technique | Algorithm strategy |
| Relationship | Foundation | Built on top of recursion |

### 🔵 The Spectrum

```text
Pure Recursion
│
│  factorial(n) = n × factorial(n-1)
│  — No choices, no undo
│
├── Recursion with branching
│   fibonacci(n) = fib(n-1) + fib(n-2)
│   — Multiple calls, no explicit undo
│
├── Recursion + memoization
│   fibMemo(n) = check cache → compute → store
│   — Avoids recomputation, still no undo
│
└── Backtracking
    N-Queens: place → recurse → unplace
    — Multiple choices, explicit undo, pruning
    │
    └── Backtracking + memoization (rare but exists)
        Some constraint satisfaction problems
        with overlapping subproblems
```

> 📁 Runnable file: `DSA Patterns/Recursion and Backtracking/Theory/16_Recursion_vs_Backtracking.cpp`

## 🏁 Summary — The Core Mental Model

Recursion is the art of trusting delegation — breaking a problem into a smaller version of itself, trusting the recursive call handles the smaller version, and combining results. It's a programming technique, not a strategy.

Backtracking is the art of systematic exploration with recovery — making a choice, exploring its consequences fully, then undoing it to try the next option. It's a problem-solving strategy that uses recursion as its engine.

**The three-word essence:**

- Recursion: Divide and delegate
- Backtracking: Choose, explore, unchoose

**The relationship in one sentence:** Backtracking is recursion that is aware of the choices it makes and reverses them when they prove fruitless — turning pure function calls into a state-aware, choice-driven exploration of all possibilities. 🚀

## ⚡ Cheat Sheet

| Problem | Choice at each step | Next start | Leaves |
|---|---|---|---|
| Subsets | take or stop | i + 1 | 2^N |
| Combinations | next larger element | i + 1 | C(N, K) |
| Combination sum | same or later element | i | exponential |
| Permutations | any unused element | used[] | N! |
| Partition a string | next cut | end + 1 | 2^(N−1) |
| N-Queens | column in this row | row + 1 | ≤ N! |
| Grid path | 4 directions | visited | ≤ 3^L |

> 🔑 Contract, base case, smaller call, combine. For backtracking: choose, explore, undo.
