# 📘 Binary Search — Complete Theory

> 🎯 After these notes you can write a bug-free binary search in any variant, prove why it ends, and recognise the hidden "search on the answer" problems that never mention searching.

## 🗺️ Roadmap

```mermaid
flowchart LR
  A["Sorted or monotone?"] --> B["Exact target"]
  A --> C["Lower / upper bound"]
  C --> D["Search on the answer"]
  C --> E["Rotated array, 2D matrix"]
  D --> F["Real-valued search"]
  F --> G["Ternary search for a peak"]
```

## 🧠 1. What IS Binary Search, Really?

Binary Search is not just "search in a sorted array." At its core, it is a technique to eliminate half the search space in every step by exploiting a monotonic property.

**The single most important idea:** if you can answer the question "is the answer ≥ mid?" consistently for all values, you can binary search on it.

This is why binary search applies far beyond arrays — it works on any answer space that is monotonic.

## 🔢 2. The Core Invariant — Why It Works

Binary search maintains a loop invariant: the answer always lies within [lo, hi].

Every iteration, you compute mid and use the condition to shrink the range by half. Since the range halves every step, after at most log₂(n) steps, lo == hi and you have your answer.

The reason it requires a sorted/monotonic structure: without monotonicity, eliminating half the range is unsafe — the answer could be anywhere.

**The key insight:** Binary search is really searching for the boundary between a region where a condition is false and a region where it is true.

```text
false false false false | true true true true
                        ^
                   This boundary is what we seek
```

## 📦 3. The Two Classic Templates

This is where most people go wrong. There are two fundamental templates, and confusing them causes off-by-one bugs.

### 🔵 Template 1 — Find Exact Target

```cpp
int binarySearch(vector<int>& arr, int target) {
    int lo = 0, hi = arr.size() - 1;

    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;  // avoid overflow

        if (arr[mid] == target)
            return mid;          // found
        else if (arr[mid] < target)
            lo = mid + 1;        // search right half
        else
            hi = mid - 1;        // search left half
    }

    return -1;  // not found
}
```

**Loop condition:** lo <= hi — because when lo == hi, there is still ONE element to check.

**Termination:** When lo > hi, the search space is empty.

### 🔵 Template 2 — Find First True (Lower Bound style)

This is the most powerful template. Use it when you need:

- First position where arr[i] >= target
- First position where a condition becomes true

```cpp
int lowerBound(vector<int>& arr, int target) {
    int lo = 0, hi = arr.size();  // hi = n, NOT n-1

    while (lo < hi) {             // NOT lo <= hi
        int mid = lo + (hi - lo) / 2;

        if (arr[mid] < target)
            lo = mid + 1;
        else
            hi = mid;             // NOT mid - 1
    }

    return lo;  // lo == hi, first position where arr[i] >= target
}
```

Why hi = arr.size() and not arr.size() - 1? Because the answer might be "beyond the last element" — i.e., target is larger than everything. We need hi to be a valid "not found" sentinel.

Why hi = mid and not mid - 1? Because mid itself might be the answer. We shrink the range to [lo, mid], not [lo, mid-1].

Why lo < hi and not lo <= hi? Because we never eliminate hi completely — we only shrink toward it. If we used lo <= hi, we'd loop forever when lo == hi.

### 🔵 Template 3 — Find Last True (Upper Bound style)

```cpp
int upperBound(vector<int>& arr, int target) {
    int lo = 0, hi = arr.size();

    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;

        if (arr[mid] <= target)
            lo = mid + 1;
        else
            hi = mid;
    }

    return lo;  // first position where arr[i] > target
                // lo - 1 = last position where arr[i] <= target
}
```

Relationship between lower\_bound and upper\_bound:

- lower\_bound(target) → first index where arr[i] >= target
- upper\_bound(target) → first index where arr[i] > target
- Count of target in array = upper\_bound(target) - lower\_bound(target)

> 📁 Runnable file: `DSA Patterns/Binary Search/Theory/01_Three_Templates.cpp`

### 🎤 Interview Q&A

**❓ Why does one template use `lo <= hi` and another `lo < hi`?**

They describe different search ranges. With `lo <= hi` the range [lo, hi] is closed, and it is empty only when lo passes hi. Every step must remove mid, so the updates are mid + 1 and mid − 1. With `lo < hi` the loop keeps a candidate alive: mid itself may be the answer, so one side uses hi = mid, and the loop ends when a single index is left. Mixing the two gives the classic bugs: `lo <= hi` with hi = mid loops forever when lo equals hi, and `lo < hi` with hi = mid − 1 can skip the answer.

**❓ How do you prove that the loop ends and that the answer is right?**

I state an invariant and a decreasing quantity. For lower bound the invariant is: every index before lo has a value smaller than the target, and every index from hi on has a value at least the target. Both branches keep it true. The length hi − lo gets smaller in every step, because mid is always strictly less than hi when rounding down. When lo meets hi, the invariant says this index is the first value that is at least the target.

## ⚡ 4. Why mid = lo + (hi - lo) / 2 and NOT (lo + hi) / 2?

This is one of the most famous bugs in programming history — discovered in a published Java binary search in 2006.

When lo and hi are both close to INT\_MAX, lo + hi overflows a 32-bit integer, wrapping around to a negative number.

```text
lo = 2,000,000,000
hi = 2,100,000,000
lo + hi = 4,100,000,000 → OVERFLOW (INT_MAX ≈ 2.1 billion)
```

**The fix:** mid = lo + (hi - lo) / 2 computes the same value but never overflows because (hi - lo) is always non-negative and smaller than hi.

## 🧮 5. Time and Space Complexity

| Scenario | Time Complexity | Space Complexity |
|---|---|---|
| Standard binary search | O(log n) | O(1) iterative |
| Recursive binary search | O(log n) | O(log n) stack |
| Binary search on answer | O(log(range) × f(n)) | O(1) |

Why O(log n)? Each step halves the search space. Starting from n: n → n/2 → n/4 → ... → 1

Number of steps = log₂(n). For n = 1,000,000,000 (1 billion), that's only \~30 steps. 🚀

## 🔍 6. Lower Bound and Upper Bound — Deep Dive

These are the two most practically useful variants.

lower\_bound(target) returns the iterator/index to the first element ≥ target.

upper\_bound(target) returns the iterator/index to the first element > target.

```cpp
vector<int> arr = {1, 2, 4, 4, 4, 7, 9};
//                 0  1  2  3  4  5  6

// lower_bound(4) → index 2  (first 4)
// upper_bound(4) → index 5  (first element after all 4s)
// Count of 4s   = 5 - 2 = 3 ✅

// lower_bound(5) → index 5  (first element >= 5, which is 7)
// upper_bound(3) → index 2  (first element > 3, which is 4)
```

STL usage in C++:

```cpp
#include <algorithm>
vector<int> arr = {1, 2, 4, 4, 4, 7, 9};

auto it1 = lower_bound(arr.begin(), arr.end(), 4);
int idx1 = it1 - arr.begin();  // 2

auto it2 = upper_bound(arr.begin(), arr.end(), 4);
int idx2 = it2 - arr.begin();  // 5

int count = idx2 - idx1;  // 3
```

> ⚠ lower\_bound and upper\_bound require the array to be sorted. Using them on unsorted data gives incorrect results silently — no crash, no warning.

> 📁 Runnable file: `DSA Patterns/Binary Search/Theory/02_STL_Lower_Upper_Bound.cpp`

## 🎯 7. Binary Search on Answer — The Most Powerful Concept

This is the technique that separates average from expert binary search knowledge.

**Core idea:** Instead of searching for a value in an array, you search for the optimal answer in the range of all possible answers.

**How to identify this pattern:**

- The problem asks for a minimum or maximum value
- You can write a function check(x) that returns true/false
- check(x) is monotonic — if check(x) is true, then check(x+1) is also true (or false for all smaller values)

**Template:**

```cpp
bool check(int mid) {
    // return true if 'mid' is a valid/feasible answer
}

int binarySearchOnAnswer(int lo, int hi) {
    // [lo, hi] is the range of possible answers
    int ans = -1;

    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;

        if (check(mid)) {
            ans = mid;      // mid is valid, try smaller/larger
            hi = mid - 1;   // for minimum answer
            // lo = mid + 1; for maximum answer
        } else {
            lo = mid + 1;   // for minimum answer
            // hi = mid - 1; for maximum answer
        }
    }

    return ans;
}
```

Classic example — Minimum days to make M bouquets:

```cpp
// Given arr[i] = bloom day of flower i
// Make m bouquets, each needs k adjacent flowers
// Find minimum days needed

bool canMake(vector<int>& arr, int m, int k, int days) {
    int bouquets = 0, consecutive = 0;
    for (int i = 0; i < (int)arr.size(); i++) {
        if (arr[i] <= days) {
            consecutive++;
            if (consecutive == k) {
                bouquets++;
                consecutive = 0;
            }
        } else {
            consecutive = 0;
        }
    }
    return bouquets >= m;
}

int minDays(vector<int>& arr, int m, int k) {
    int lo = 1, hi = *max_element(arr.begin(), arr.end());
    int ans = -1;

    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (canMake(arr, m, k, mid)) {
            ans = mid;
            hi = mid - 1;  // try to do better (fewer days)
        } else {
            lo = mid + 1;
        }
    }

    return ans;
}
```

### 📊 Diagram

➕ The answers form one block of "no" followed by one block of "yes". Binary search finds the border:

```mermaid
flowchart LR
  A["guess mid"] --> B{"check(mid) possible?"}
  B -->|"yes"| C["save mid, try smaller: hi = mid - 1"]
  B -->|"no"| D["need more: lo = mid + 1"]
  C --> E["repeat until lo > hi"]
  D --> E
```

> 📁 Runnable file: `DSA Patterns/Binary Search/Theory/03_Binary_Search_on_Answer.cpp`

### 🎤 Interview Q&A

**❓ How do you recognise that a problem can be solved by binary search on the answer?**

Three signs help. The problem asks for a minimum of a maximum, a maximum of a minimum, or the smallest value that is enough. Finding the best value directly is hard, but checking one fixed value is easy. And the check is monotone: if a capacity of 10 works, then 11 works too. Then I set lo to the smallest possible answer, hi to one that surely works, and binary search. The total time is the cost of the check times the log of the range, usually about 30 checks. I always prove monotonicity in one sentence before coding, because without it the search returns a random border.

**❓ In "ship packages in D days", what are the right bounds?**

The lowest capacity is the largest package, since a smaller ship could never carry it. The highest is the sum of all packages, which ships everything in one day. Starting from 0 or 1 is a hidden bug, because the greedy check may accept a capacity that is smaller than one package. The check itself fills each day greedily and counts days in O(N), so the whole solution is O(N log(sum)).

## 🏗️ 8. Binary Search on Rotated Arrays

A sorted array that has been rotated retains a crucial property: at least one half is always sorted.

```text
Original:  [1, 2, 3, 4, 5, 6, 7]
Rotated:   [4, 5, 6, 7, 1, 2, 3]
                     ^
                  pivot here
```

**Algorithm:**

1. Find mid
2. Determine which half is sorted (compare arr[lo] with arr[mid])
3. Check if target lies in the sorted half
4. Eliminate the other half

```cpp
int searchRotated(vector<int>& arr, int target) {
    int lo = 0, hi = arr.size() - 1;

    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;

        if (arr[mid] == target)
            return mid;

        // Left half is sorted
        if (arr[lo] <= arr[mid]) {
            if (arr[lo] <= target && target < arr[mid])
                hi = mid - 1;   // target in left sorted half
            else
                lo = mid + 1;   // target in right half
        }
        // Right half is sorted
        else {
            if (arr[mid] < target && target <= arr[hi])
                lo = mid + 1;   // target in right sorted half
            else
                hi = mid - 1;   // target in left half
        }
    }

    return -1;
}
```

> ⚠ Edge case with duplicates: If arr[lo] == arr[mid], you can't determine which side is sorted. The fix: lo++ to skip the duplicate. This degrades worst-case to O(n).

> 📁 Runnable file: `DSA Patterns/Binary Search/Theory/04_Search_in_Rotated_Array.cpp`

### 🎤 Interview Q&A

**❓ How can you search a rotated array in O(log N) when it is not fully sorted?**

At any mid, at least one half is sorted, because the break point can be in only one half. I compare arr[lo] with arr[mid] to find the sorted half, and then test if the target lies between its two ends. If it does, I continue there, otherwise in the other half. Each step still removes half of the elements. With duplicates, arr[lo], arr[mid] and arr[hi] may be equal and nothing can be decided, so I move both ends by one, and the worst case becomes O(N).

## 🌀 9. Finding the Pivot in a Rotated Array

The pivot is the index of the minimum element (the rotation point).

```cpp
int findPivot(vector<int>& arr) {
    int lo = 0, hi = arr.size() - 1;

    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;

        if (arr[mid] > arr[hi])
            lo = mid + 1;  // min is in right half
        else
            hi = mid;      // mid could be the min
    }

    return lo;  // index of minimum element
}
```

Why compare arr[mid] with arr[hi] and not arr[lo]?

Because arr[hi] is always a reliable reference point — the right endpoint never "jumps" sides during the search. arr[lo] can be tricky because it might be the largest element (if the rotation point is between lo and mid).

> 📁 Runnable file: `DSA Patterns/Binary Search/Theory/05_Find_Pivot.cpp`

## 🧩 10. Binary Search on 2D Matrix

Type 1 — Row-wise and column-wise sorted (each row sorted, first element of row > last of previous row):

Treat the 2D matrix as a flattened 1D sorted array.

```cpp
bool searchMatrix(vector<vector<int>>& mat, int target) {
    int rows = mat.size(), cols = mat[0].size();
    int lo = 0, hi = rows * cols - 1;

    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        int val = mat[mid / cols][mid % cols];  // 2D index from 1D mid

        if (val == target)  return true;
        if (val < target)   lo = mid + 1;
        else                hi = mid - 1;
    }

    return false;
}
```

Type 2 — Each row sorted, each column sorted (but NOT the strict row-first ordering):

Binary search doesn't directly apply here. Use the staircase search from top-right corner — O(m + n). This is NOT binary search, it's a two-pointer technique.

> 📁 Runnable file: `DSA Patterns/Binary Search/Theory/06_Search_2D_Matrix.cpp`

## 🔴 11. Edge Cases Every Expert Knows

🔴 Empty array: arr.size() == 0 — your hi = arr.size() - 1 becomes -1 (underflow for unsigned types!). Always check n == 0 first, or use hi = (int)arr.size() - 1.

```cpp
// DANGEROUS with unsigned:
int hi = arr.size() - 1;  // if arr is empty, this wraps to UINT_MAX

// SAFE:
int hi = (int)arr.size() - 1;  // gives -1, loop doesn't execute
```

🔴 Single element array: lo == hi == 0. Loop runs once, checks arr[0]. Works correctly for all three templates.

🔴 All elements equal: arr = [5, 5, 5, 5, 5], searching for 5.

- lower\_bound(5) → 0 ✅
- upper\_bound(5) → 5 ✅
- Exact search → finds some index, not necessarily 0

🔴 Target smaller than all elements:

- lower\_bound → returns 0
- upper\_bound → returns 0
- Exact search → returns -1

🔴 Target larger than all elements:

- lower\_bound → returns n (past the end)
- upper\_bound → returns n (past the end)
- Exact search → returns -1

> ⚠ Always check if lower\_bound returned a valid index before accessing it!

```cpp
int idx = lower_bound(arr.begin(), arr.end(), target) - arr.begin();
if (idx < arr.size() && arr[idx] == target) {
    // target exists
}
```

🔴 Integer overflow in mid computation: Already covered — always use lo + (hi - lo) / 2.

🔴 Infinite loop in Template 2: If you write hi = mid - 1 instead of hi = mid in lower bound, you might skip the answer. If you write lo = mid instead of lo = mid + 1 in some branches, you can get stuck with lo == hi - 1 forever.

## 📐 12. Binary Search on Floating Point Answers

When the answer is a real number (not integer), binary search on the continuous range.

```cpp
// Find square root of x with precision 1e-6
double sqrtBS(double x) {
    double lo = 0, hi = max(1.0, x);

    for (int iter = 0; iter < 100; iter++) {  // 100 iterations gives ~10^-30 precision
        double mid = (lo + hi) / 2.0;

        if (mid * mid < x)
            lo = mid;
        else
            hi = mid;
    }

    return lo;
}
```

Why 100 iterations instead of while (hi - lo > 1e-9)?

Using a fixed iteration count avoids floating point rounding issues where hi - lo might never reach exactly 1e-9, causing an infinite loop. 100 iterations on range [0, 10^9] gives precision of 10^9 / 2^100 ≈ 10^{-21}.

> ⚠ Note: For floating point binary search, mid = (lo + hi) / 2 is fine — no integer overflow risk since double handles the range.

> 📁 Runnable file: `DSA Patterns/Binary Search/Theory/07_Square_Root_Real.cpp`

## 🔁 13. The Monotonicity Principle — Formal Understanding

Binary search works on any totally ordered set where you can define a predicate P(x) such that:

```text
P(x) = false for x < boundary
P(x) = true  for x >= boundary
```

This is called a monotone predicate. The array doesn't need to contain integers — it just needs to be ordered.

**Examples of monotone predicates:**

| Problem | Predicate P(mid) |
|---|---|
| Find first ≥ target | arr[mid] >= target |
| Min speed to finish in H hours | canFinish(speed=mid, H) |
| Kth smallest in matrix | count of elements ≤ mid >= k |
| Allocate minimum pages | canAllocate(maxPages=mid, students) |
| Aggressive cows | canPlace(minDist=mid, cows) |

**The mental check:** Before writing binary search on answer, ask: "If I can do it with x, can I definitely do it with x+1?" (for maximization) "If I can't do it with x, can I definitely not do it with x-1?" (for minimization)

If the answer is yes, the predicate is monotone and binary search applies. ✅

## 🎓 14. Classic Problems and How to Recognize Them

> 📌 "Find first/last occurrence of element" → lower\_bound / upper\_bound on sorted array.

> 📌 "Find square root / nth root" → Binary search on floating point answer.

> 📌 "Minimize the maximum" or "Maximize the minimum" → Binary search on answer. These phrases are near-perfect signals.

> 📌 "Is it possible to achieve X with constraint Y?" → If the answer is monotone in X → binary search on X.

> 📌 "Kth smallest/largest element in sorted matrix or merged sorted arrays" → Binary search on value, count elements ≤ mid.

> 📌 "Capacity to ship packages in D days" → Binary search on capacity, check if feasible.

> 📌 "Aggressive cows / place K elements with minimum distance" → Binary search on the minimum distance.

## 🔗 15. Recursive Binary Search

The iterative version is almost always preferred (O(1) space), but understanding the recursive form deepens intuition.

```cpp
int binarySearchRecursive(vector<int>& arr, int target, int lo, int hi) {
    if (lo > hi)
        return -1;  // base case: not found

    int mid = lo + (hi - lo) / 2;

    if (arr[mid] == target)
        return mid;
    else if (arr[mid] < target)
        return binarySearchRecursive(arr, target, mid + 1, hi);
    else
        return binarySearchRecursive(arr, target, lo, mid - 1);
}

// Call: binarySearchRecursive(arr, target, 0, arr.size() - 1)
```

**Recursion depth:** O(log n) — each call halves the search space. For n = 10^6, depth ≈ 20. This is safe.

When might recursion cause a stack overflow with binary search? Almost never, since depth is logarithmic. Compare this to DFS on a chain graph which can have depth O(n).

> 📁 Runnable file: `DSA Patterns/Binary Search/Theory/08_Recursive_Binary_Search.cpp`

## 🏆 16. The Questions You Should Answer Cold

**❓ Why must the array be sorted for binary search?**

Because we eliminate half the search space based on the comparison at mid. If the array isn't sorted, there's no guarantee the answer isn't in the eliminated half.

**❓ What's the difference between lower\_bound and upper\_bound?**

lower\_bound(x) finds first element ≥ x. upper\_bound(x) finds first element > x. They differ only for elements equal to x.

**❓ Can binary search work on a linked list?**

Technically yes, but it degrades to O(n log n) because finding mid requires O(n) traversal each time. Not useful in practice. Arrays win here (same reason as random access).

**❓ When does binary search give wrong results without crashing?**

When applied to an unsorted array. The algorithm runs silently and returns a wrong answer. Always verify the sorted precondition.

**❓ What is the search space for "binary search on answer" problems?**

It is [min\_possible\_answer, max\_possible\_answer]. For example, if the answer is a speed between 1 and 10^7, the search space is [1, 10^7].

**❓ What if there are multiple valid answers?**

Binary search finds A valid answer. To find the first or last valid answer, use lower/upper bound style templates.

**❓ Is std::binary\_search in C++ STL the same as what we implement?**

No! std::binary\_search only returns true/false (whether element exists). It does NOT return the index. Use lower\_bound to get the index.

## 🔢 17. Important Mathematical Properties

**Number of iterations:** ⌈log₂(n)⌉

For n = 10: 4 iterations For n = 100: 7 iterations For n = 10^6: 20 iterations For n = 10^9: 30 iterations For n = 10^18: 60 iterations

This is why binary search on answer with lo = 1, hi = 10^9 costs only 30 iterations of your check() function — incredibly efficient.

**Total comparisons:** At most ⌊log₂(n)⌋ + 1

Probability of finding target at first mid: 1/n for random input (mid is just one specific element)

## 🌀 18. Ternary Search — When Binary Isn't Enough

Binary search finds a boundary between false and true. But what if the function is unimodal (goes up then down, or down then up) and you want the peak/valley?

That's ternary search — divide the range into thirds and eliminate one-third each step.

```cpp
// Find maximum of a unimodal function f(x) on [lo, hi]
double ternarySearch(double lo, double hi) {
    for (int iter = 0; iter < 200; iter++) {
        double m1 = lo + (hi - lo) / 3.0;
        double m2 = hi - (hi - lo) / 3.0;

        if (f(m1) < f(m2))
            lo = m1;
        else
            hi = m2;
    }

    return (lo + hi) / 2.0;  // approximate peak location
}
```

**Time complexity:** O(log₁.₅(n)) ≈ O(log n) — slightly worse than binary search's O(log₂(n)) but still logarithmic.

**Key difference from binary search:** Ternary search works on functions without a strict monotone predicate — just unimodality.

> 📁 Runnable file: `DSA Patterns/Binary Search/Theory/09_Ternary_Search.cpp`

### 🎤 Interview Q&A

**❓ When do you need ternary search, and can binary search replace it?**

Ternary search finds the peak or valley of a unimodal function, one that rises and then falls. Comparing two inner points removes one third per step. It needs strict monotonicity on both sides, since a flat part makes the comparison useless. On integers I usually prefer binary search on the slope: compare f(mid) with f(mid + 1). If f(mid) is smaller, the peak is to the right. This needs fewer steps and avoids errors with small ranges.

## 🏁 Summary — The Core Mental Model

Binary search is about eliminating impossibilities. Every step, you look at the middle and ask: "Can the answer be in the left half? Or the right half?" One of those halves is guaranteed to be irrelevant, so you throw it away.

**The three things to nail every time:**

1. Loop condition — lo <= hi for exact search, lo < hi for boundary search
2. mid update — always lo + (hi - lo) / 2 to prevent overflow
3. lo/hi update — never create a loop that doesn't shrink the range

**The power hierarchy:**

- Standard binary search → searches for exact value
- lower\_bound / upper\_bound → searches for boundary position
- Binary search on answer → searches for optimal value in answer space
- Ternary search → searches for peak in unimodal functions

Everything in binary search theory — correctness, the off-by-one minefield, floating point variants, answer space searching — is a consequence of or a response to the single fact: monotonicity lets you safely discard half the possibilities at every step.

## ⚡ Cheat Sheet

| Goal | Condition at mid | Move | Result |
|---|---|---|---|
| Exact value | a[mid] == x | return, else lo = mid+1 or hi = mid−1 | index or −1 |
| First value ≥ x | a[mid] >= x | save and hi = mid−1 | lower_bound |
| First value > x | a[mid] > x | save and hi = mid−1 | upper_bound |
| Count of x | — | — | upper_bound − lower_bound |
| Minimum feasible answer | check(mid) | save and hi = mid−1 | smallest yes |
| Maximum feasible answer | check(mid) | save and lo = mid+1 | largest yes |
| Peak of a unimodal function | f(mid) < f(mid+1) | lo = mid+1 else hi = mid | peak index |

> 🔑 Sorted is not required, **monotone** is. mid = lo + (hi − lo)/2. For real numbers run about 100 fixed iterations.
