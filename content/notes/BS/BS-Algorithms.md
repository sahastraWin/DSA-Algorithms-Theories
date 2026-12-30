# 📘 Binary Search — Algorithms and Programs

> 🎯 After these notes you can code 15 binary-search techniques, from the plain search to parallel search and the Aliens trick, and say when each one is needed.

## 🗺️ Roadmap

```mermaid
flowchart LR
  A["Binary search family"] --> B["On arrays: 1, 2, 10, 14, 15"]
  A --> C["On answers: 3, 4, 7, 8"]
  A --> D["Unimodal: 5, 6"]
  A --> E["On structures: 9, 11, 12, 13"]
```

## 1. 🏛️ Standard Binary Search

**Category:** Classical Search | Type: Divide & Conquer

**Theory:** The classic algorithm. Works on a sorted array. Repeatedly divides the search space in half by comparing the middle element with the target. If mid == target → found. If target < mid → search left half. If target > mid → search right half.

**Key Insight:** Each step eliminates half the remaining elements → O(log n)

**Invariant:** Answer always lies within [lo, hi]

```cpp
int lo = 0, hi = n - 1;
while (lo <= hi) {
    int mid = lo + (hi - lo) / 2;
    if (arr[mid] == target) return mid;
    else if (arr[mid] < target) lo = mid + 1;
    else hi = mid - 1;
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Binary Search/Exercises/01_standard_binary_search.cpp`

```cpp file="Binary Search/Exercises/01_standard_binary_search.cpp"
```

## 2. ⬇️⬆️ Lower / Upper Bound

**Category:** Classical Search | Type: Divide & Conquer

**Theory:**

- Lower Bound → First position where arr[i] >= x (first element not less than x)
- Upper Bound → First position where arr[i] > x (first element greater than x)

Used for counting occurrences, range queries, and insertion points.

**Key Insight:** Instead of checking equality, you keep narrowing based on a condition and store the last valid answer.

```cpp
// Lower Bound (first >= x)
int lo = 0, hi = n, ans = n;
while (lo <= hi) {
    int mid = (lo + hi) / 2;
    if (arr[mid] >= x) { ans = mid; hi = mid - 1; }
    else lo = mid + 1;
}

// Upper Bound (first > x)
// same but condition: arr[mid] > x
```

> 💡 STL: lower\_bound(arr, arr+n, x) and upper\_bound(arr, arr+n, x)

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Binary Search/Exercises/02_lower_upper_bound.cpp`

```cpp file="Binary Search/Exercises/02_lower_upper_bound.cpp"
```

## 3. 🎯 Real Number Binary Search

**Category:** Classical Search | Type: Divide & Conquer

**Theory:** When the answer is a real/decimal number (not integer), we can't do mid+1 or mid-1. Instead we run a fixed number of iterations (usually 100–200) or until hi - lo < 1e-9.

**Used in problems like:** "Find square root with precision 1e-9", "Find the optimal value in a continuous range".

**Key Insight:** The search space shrinks geometrically. After 100 iterations, precision is (hi-lo) / 2^100 ≈ negligible.

```cpp
double lo = 0, hi = 1e9;
for (int i = 0; i < 100; i++) {
    double mid = (lo + hi) / 2;
    if (check(mid)) hi = mid;
    else lo = mid;
}
// Answer ≈ lo (or hi)
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Binary Search/Exercises/03_real_number_binary_search.cpp`

```cpp file="Binary Search/Exercises/03_real_number_binary_search.cpp"
```

## 4. 🔧 Binary Search on Answer

**Category:** Optimization | Type: CP Technique

**Theory:** You don't search in an array — you binary search on the answer itself. The answer space must be monotonic: if answer x is valid, then all answers > x (or < x) are also valid/invalid.

**Classic pattern:** "Maximize the minimum" or "Minimize the maximum" → binary search on the answer, check feasibility with a greedy/condition.

**Examples:** Allocate books, aggressive cows, painter's partition.

```cpp
int lo = minPossible, hi = maxPossible, ans = -1;
while (lo <= hi) {
    int mid = (lo + hi) / 2;
    if (isPossible(mid)) { ans = mid; lo = mid + 1; } // or hi = mid-1
    else hi = mid - 1;
}
```

🟡 The isPossible(mid) function is usually O(n) greedy → total: O(n log n)

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Binary Search/Exercises/04_binary_search_on_answer.cpp`

```cpp file="Binary Search/Exercises/04_binary_search_on_answer.cpp"
```

### 🎤 Interview Q&A

**❓ What makes a check function good?**

It must be monotone and fast. Monotone means that once it returns true for a value, it stays true for all larger (or all smaller) values. Fast usually means O(N) or O(N log N), because it runs 30 to 60 times. It should also be free of side effects: a frequent bug is that a counter or an array is not reset between calls. I test it separately with values just below and just above a known answer.

## 5. 🏔️ Ternary Search

**Category:** Optimization | Type: Divide & Conquer

**Theory:** Used to find the peak or valley of a unimodal function (strictly increases then strictly decreases, or vice versa). Divides range into 3 parts using two midpoints m1 and m2. Eliminates the third where the peak cannot lie.

**Key Insight:** If f(m1) < f(m2) → peak is in right part, discard left third. Else discard right third.

Cannot use regular BS because there's no target — the function just has one peak.

```cpp
double lo = 0, hi = 1e9;
for (int i = 0; i < 200; i++) {
    double m1 = lo + (hi - lo) / 3;
    double m2 = hi - (hi - lo) / 3;
    if (f(m1) < f(m2)) lo = m1;
    else hi = m2;
}
// peak ≈ (lo + hi) / 2
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Binary Search/Exercises/05_ternary_search.cpp`

```cpp file="Binary Search/Exercises/05_ternary_search.cpp"
```

## 6. 🌟 Golden Section Search

**Category:** Optimization | Type: Optimization

**Theory:** A more efficient version of Ternary Search. Instead of splitting into 3 equal parts, uses the golden ratio φ ≈ 1.618 to place the two probe points. The key advantage: one probe point from the previous iteration can be reused in the next, saving one function evaluation per step.

**Key Insight:** Ternary Search evaluates f twice per iteration always. Golden Section reuses one point → \~1.44x fewer evaluations asymptotically.

```cpp
const double phi = (sqrt(5) - 1) / 2; // ≈ 0.618
double lo = 0, hi = 1e9;
double m1 = hi - phi * (hi - lo);
double m2 = lo + phi * (hi - lo);
for (int i = 0; i < 200; i++) {
    if (f(m1) < f(m2)) { lo = m1; m1 = m2; m2 = lo + phi*(hi-lo); }
    else { hi = m2; m2 = m1; m1 = hi - phi*(hi-lo); }
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Binary Search/Exercises/06_golden_section_search.cpp`

```cpp file="Binary Search/Exercises/06_golden_section_search.cpp"
```

## 7. ⚡ Parallel Binary Search

**Category:** Advanced CP | Type: Advanced CP

**Theory:** When you have multiple independent binary searches running simultaneously and each check() call is expensive (e.g., needs a full array scan), you can batch all mid-point checks together in one pass.

Instead of doing Q binary searches × log(N) iterations × O(N) check = O(QN logN), you process all searches in one pass per layer → O((N + Q) log N).

**Key Insight:** All binary searches are at the same "depth level" simultaneously. In each round, for every query, compute its mid, batch-check all mids together, then update lo/hi for each query.

```cpp
// Each query i has: lo[i], hi[i]
// Repeat log(maxVal) times:
for (int iter = 0; iter < LOG; iter++) {
    vector<vector<int>> groups(maxVal + 1);
    for (int i = 0; i < Q; i++) {
        if (lo[i] < hi[i]) groups[(lo[i]+hi[i])/2].push_back(i);
    }
    // Process all groups in one sweep, update lo[i]/hi[i]
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Binary Search/Exercises/07_parallel_binary_search.cpp`

```cpp file="Binary Search/Exercises/07_parallel_binary_search.cpp"
```

## 8. 🧬 WQS Binary Search / Aliens Trick

**Category:** Advanced CP | Type: DP / Binary Search

**Theory:** Used when you have a DP problem: "solve with exactly K items" but K makes the DP an extra dimension (too slow).

**Trick:** Add a penalty cost λ for each item used. Binary search on λ until the optimal solution naturally uses exactly K items. This converts a constrained DP into an unconstrained one.

**Key Insight:** The optimal value as a function of K is concave → as you increase λ, the number of items used decreases monotonically → binary search on λ.

```cpp
// dp_with_penalty(lambda) = solve DP where each item costs +lambda
// Binary search on lambda:
double lo = -1e9, hi = 1e9;
for (int i = 0; i < 200; i++) {
    double mid = (lo + hi) / 2;
    if (countUsed(mid) > K) lo = mid; // using too many → increase penalty
    else hi = mid;
}
```

> 🔥 Famous use: IOI 2016 "Aliens" problem — hence the name

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Binary Search/Exercises/08_wqs_binary_search_aliens.cpp`

```cpp file="Binary Search/Exercises/08_wqs_binary_search_aliens.cpp"
```

### 🎤 Interview Q&A

**❓ Explain the Aliens trick in simple words.**

Suppose we must choose exactly K items, and the DP with a counter dimension is too slow. We drop the counter and add a penalty λ for every chosen item. With a large penalty the best solution takes few items, with a small one it takes many. If the best value as a function of K is concave or convex, some λ makes exactly K items optimal, so we binary search λ and run the simple DP each time. At the end λ·K is added back. The convexity is the condition to check, and ties must be broken in a fixed way, for example always choosing the fewest items.

## 9. 🌊 Fractional Cascading

**Category:** Advanced CP | Type: Data Structure

**Theory:** If you need to binary search for the same value across multiple sorted lists (e.g., in a tree or segment structure), doing O(log n) per list is wasteful. Fractional Cascading links the lists by merging every other element of list i+1 into list i. This allows you to "cascade" the search result from one level to the next in O(1) per level instead of O(log n).

**Key Insight:** After preprocessing, searching K lists takes O(log n + K) instead of O(K log n).

```text
List 1: [3, 10, 17, 26, 51] ← merged with elements from List 2
List 2: [6, 19, 28, 35, 54]
Pointers connect positions between lists → cascade in O(1) per level
```

📚 Used in computational geometry (range trees, segment trees with fractional cascading). Rarely coded from scratch in CP — conceptually important.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Binary Search/Exercises/09_fractional_cascading.cpp`

```cpp file="Binary Search/Exercises/09_fractional_cascading.cpp"
```

## 10. 📈 Exponential Search

**Category:** Advanced CP | Type: Searching

**Theory:** Useful when the array is infinite or very large and you don't know the size. First find the range by doubling: check index 1, 2, 4, 8, 16... until you find a value ≥ target. Then do standard binary search in [prev, current].

**Key Insight:** Works beautifully for unbounded/infinite arrays. Also faster than binary search when element is near the beginning (range-finding is O(log i) where i is the answer's position).

```cpp
int lo = 0, hi = 1;
while (arr[hi] < target) { lo = hi; hi *= 2; } // double until overshoot
// now binary search in [lo, hi]
int mid;
while (lo <= hi) {
    mid = (lo + hi) / 2;
    if (arr[mid] == target) return mid;
    else if (arr[mid] < target) lo = mid + 1;
    else hi = mid - 1;
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Binary Search/Exercises/10_exponential_search.cpp`

```cpp file="Binary Search/Exercises/10_exponential_search.cpp"
```

## 11. 🌲 Binary Lifting

**Category:** Tree/Graph | Type: Optimization

**Theory:** A technique to jump up a tree in O(log n) instead of O(n). Precompute up[v][j] = the 2^j-th ancestor of node v. To find the k-th ancestor, decompose k in binary and make jumps of power-of-2 sizes.

**Key Insight:** Any jump of size k can be broken into at most log(k) power-of-2 jumps. Precomputation: O(n log n). Each query: O(log n).

```cpp
// Preprocessing
up[v][0] = parent[v]; // direct parent
for (int j = 1; j < LOG; j++)
    up[v][j] = up[up[v][j-1]][j-1]; // 2^j ancestor

// Find k-th ancestor of v
for (int j = 0; j < LOG; j++)
    if ((k >> j) & 1) v = up[v][j];
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Binary Search/Exercises/11_binary_lifting.cpp`

```cpp file="Binary Search/Exercises/11_binary_lifting.cpp"
```

### 🎤 Interview Q&A

**❓ How is binary lifting related to binary search?**

up[v][j] stores the 2^j-th ancestor. To find the highest ancestor that still satisfies a condition, we try jumps from the largest power down to 1 and take a jump only if the condition still holds afterwards. That is a binary search on the length of the path, one bit at a time. Building the table costs O(N log N) and every query O(log N). The same idea works for "next element" functions, not only for trees.

## 12. 🔗 LCA (Lowest Common Ancestor) via Binary Lifting

**Category:** Tree/Graph | Type: Tree Algorithm

**Theory:** Find the deepest common ancestor of two nodes u and v in a tree. Using binary lifting: first bring both nodes to the same depth (using binary jumps), then jump both simultaneously until they meet.

**Key Insight:** Two-phase approach:

1. Equalize depths using binary lifting
2. Binary search for the point where ancestors diverge

```cpp
// Assume depth[] and up[][] are precomputed
int lca(int u, int v) {
    if (depth[u] < depth[v]) swap(u, v);
    int diff = depth[u] - depth[v];
    for (int j = 0; j < LOG; j++)         // equalize depth
        if ((diff >> j) & 1) u = up[u][j];
    if (u == v) return u;
    for (int j = LOG-1; j >= 0; j--)      // find LCA
        if (up[u][j] != up[v][j]) { u = up[u][j]; v = up[v][j]; }
    return up[u][0];
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Binary Search/Exercises/12_lca_binary_lifting.cpp`

```cpp file="Binary Search/Exercises/12_lca_binary_lifting.cpp"
```

## 13. 📐 Binary Search on Convex Hull

**Category:** Geometry | Type: Geometry

**Theory:** Given a convex polygon, find a tangent line from an external point, or find the point with maximum/minimum projection along a direction. Since convex hull vertices are sorted angularly, you can binary search for the optimal vertex instead of linear scan.

**Key Insight:** The dot product (or cross product) of consecutive vertices with a direction vector is unimodal on a convex hull → ternary or binary search applies.

```cpp
// Find point on convex hull with max dot product with direction d
int lo = 0, hi = hull.size() - 1;
while (lo < hi) {
    int mid = (lo + hi) / 2;
    if (dot(hull[mid+1], d) > dot(hull[mid], d)) lo = mid + 1;
    else hi = mid;
}
// hull[lo] is the answer
```

⚙ Used in Convex Hull Trick, finding supporting lines, rotating calipers optimization

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Binary Search/Exercises/13_binary_search_convex_hull.cpp`

```cpp file="Binary Search/Exercises/13_binary_search_convex_hull.cpp"
```

## 14. 🔲 2D Matrix Search

**Category:** Miscellaneous | Type: Searching

**Theory:** Search in a matrix where:

- Type 1 (fully sorted): Each row's last element < next row's first → treat as 1D array, binary search with index mapping
- Type 2 (row+col sorted): Rows sorted left→right, cols sorted top→bottom → Staircase search from top-right corner

```cpp
// Type 1: treat as 1D
int lo = 0, hi = m*n - 1;
while (lo <= hi) {
    int mid = (lo+hi)/2;
    int val = matrix[mid/n][mid%n]; // 🔑 key mapping
    if (val == target) return true;
    else if (val < target) lo = mid+1;
    else hi = mid-1;
}

// Type 2: staircase O(m+n)
int r = 0, c = n-1;
while (r < m && c >= 0) {
    if (matrix[r][c] == target) return true;
    else if (matrix[r][c] > target) c--;
    else r++;
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Binary Search/Exercises/14_2d_matrix_search.cpp`

```cpp file="Binary Search/Exercises/14_2d_matrix_search.cpp"
```

## 15. 📊 Interpolation Search

**Category:** Miscellaneous | Type: Searching

**Theory:** An improvement over binary search for uniformly distributed sorted data. Instead of always going to the midpoint, it estimates where the target likely is using linear interpolation — like how you'd search a phone book (go near 'Z' for names starting with Z).

**Formula:** pos = lo + ((target - arr[lo]) \* (hi - lo)) / (arr[hi] - arr[lo])

**Time Complexity:**

- Best/Average (uniform): O(log log n) 🚀
- Worst case (skewed): O(n) ⚠

```cpp
int lo = 0, hi = n - 1;
while (lo <= hi && target >= arr[lo] && target <= arr[hi]) {
    int pos = lo + ((long long)(target - arr[lo]) * (hi - lo))
                  / (arr[hi] - arr[lo]); // 🔑 interpolation formula
    if (arr[pos] == target) return pos;
    else if (arr[pos] < target) lo = pos + 1;
    else hi = pos - 1;
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Binary Search/Exercises/15_interpolation_search.cpp`

```cpp file="Binary Search/Exercises/15_interpolation_search.cpp"
```

### 🎤 Interview Q&A

**❓ Why does nobody use interpolation search by default if it is O(log log N)?**

That bound is only an average for values that are spread evenly. The method guesses the position from the value, so for skewed data, such as exponentially growing keys, it can move by one element per step and take O(N). It also needs a division and careful overflow handling. Binary search has a guaranteed O(log N), about 20 steps for a million elements, so the possible gain is small. It pays off when each access is expensive, for example on disk, and the distribution is known.

## ⚡ Cheat Sheet — Quick Reference Summary

| # | Algorithm | Time | Use When |
|---|---|---|---|
| 1 | Standard BS | O(log n) | Sorted array, find value |
| 2 | Lower/Upper Bound | O(log n) | First ≥x or first >x |
| 3 | Real Number BS | O(100 iters) | Continuous / decimal answer |
| 4 | BS on Answer | O(n log n) | Min-max / Max-min problems |
| 5 | Ternary Search | O(log n) | Unimodal function peak/valley |
| 6 | Golden Section | O(log n) | Unimodal, fewer f() calls |
| 7 | Parallel BS | O((N+Q)logN) | Many BS queries, expensive check |
| 8 | WQS/Aliens | O(n log V) | DP with exactly K items |
| 9 | Fractional Cascading | O(log n + K) | Same query across K sorted lists |
| 10 | Exponential Search | O(log i) | Unbounded / infinite arrays |
| 11 | Binary Lifting | O(n log n) pre, O(log n) query | K-th ancestor in tree |
| 12 | LCA Binary Lifting | O(n log n) pre, O(log n) query | Lowest common ancestor |
| 13 | BS on Convex Hull | O(log n) | Tangents, max projection |
| 14 | 2D Matrix Search | O(log mn) or O(m+n) | Sorted matrix |
| 15 | Interpolation Search | O(log log n) avg | Uniformly distributed data |

