# 📘 Array Algorithms — Algorithms and Programs

> 🎯 After these notes you can code the 21 most used array techniques, from binary search to quickselect, and explain the invariant of each.

## 🗺️ Roadmap

```mermaid
flowchart LR
  A["Array algorithms"] --> B["Search: 1-3"]
  A --> C["Sort: 4-6"]
  A --> D["Subarray and range: 7-11"]
  A --> E["Suffix structures: 12-13"]
  A --> F["Intervals and two pointers: 14-17"]
  A --> G["Voting, flag, shuffle, select: 18-21"]
```

## 🔍 SEARCHING

### 1. Linear Search

**Theory:** Check every element one by one from left to right until found. No precondition on array.

- Time: O(n) | Space: O(1)

```cpp
for(int i = 0; i < n; i++)
    if(arr[i] == target) return i;
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Array/Exercises/01_linear_search.cpp`

```cpp file="Array/Exercises/01_linear_search.cpp"
```

### 2. Binary Search

**Theory:** Works on sorted arrays. Repeatedly halve the search space by comparing mid element. If target < mid, go left; else go right.

- Time: O(log n) | Space: O(1)

```cpp
int lo = 0, hi = n-1;
while(lo <= hi) {
    int mid = lo + (hi-lo)/2;
    if(arr[mid] == target) return mid;
    else if(arr[mid] < target) lo = mid+1;
    else hi = mid-1;
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Array/Exercises/02_binary_search.cpp`

```cpp file="Array/Exercises/02_binary_search.cpp"
```

### 3. Ternary Search

**Theory:** Divides the range into 3 parts using two mid points. Mostly used on unimodal functions (not arrays like binary search). Eliminates ⅓ of search space each step.

- Time: O(log₃ n) | Space: O(1)

```cpp
int m1 = lo + (hi-lo)/3;
int m2 = hi - (hi-lo)/3;
if(arr[m1] == target) return m1;
if(arr[m2] == target) return m2;
if(target < arr[m1]) hi = m1-1;
else if(target > arr[m2]) lo = m2+1;
else lo = m1+1, hi = m2-1;
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Array/Exercises/03_ternary_search.cpp`

```cpp file="Array/Exercises/03_ternary_search.cpp"
```

## 🔃 SORTING

### 4. Bubble / Selection / Insertion Sort

**Theory:**

- 🟡 Bubble: Repeatedly swap adjacent elements if out of order. Largest bubbles to end.
- 🎯 Selection: Find minimum from unsorted part, place at front.
- 🃏 Insertion: Pick each element and insert into its correct position in the sorted part.
- All: Time O(n²) | Best for small/nearly sorted arrays

```cpp
// Insertion Sort (most useful of the 3)
for(int i = 1; i < n; i++) {
    int key = arr[i], j = i-1;
    while(j >= 0 && arr[j] > key) arr[j+1] = arr[j--];
    arr[j+1] = key;
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Sorting/05_Merge_Sort.cpp`

```cpp file="Sorting/05_Merge_Sort.cpp"
```

### 5. Merge / Quick / Heap Sort

**Theory:**

- 🔀 Merge Sort: Divide array into halves recursively, then merge sorted halves. Stable. O(n log n) always.
- ⚡ Quick Sort: Pick a pivot, partition array around it (smaller left, larger right). O(n log n) avg, O(n²) worst.
- 🏔️ Heap Sort: Build a max-heap, repeatedly extract max. O(n log n) always, in-place.

```cpp
// Quick Sort partition (core idea)
int pivot = arr[hi], i = lo-1;
for(int j = lo; j < hi; j++)
    if(arr[j] <= pivot) swap(arr[++i], arr[j]);
swap(arr[i+1], arr[hi]);
```

```cpp
// Merge step (core idea)
while(i<=m && j<=r) {
    if(arr[i]<=arr[j]) tmp.push_back(arr[i++]);
    else tmp.push_back(arr[j++]);
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Sorting/06_Quick_Sort.cpp`

```cpp file="Sorting/06_Quick_Sort.cpp"
```

### 6. Counting / Radix / Bucket Sort

**Theory:**

- 🔢 Counting Sort: Count frequency of each element. Works when range is small. O(n+k).
- 📊 Radix Sort: Sort digit by digit from least significant to most. O(d×n).
- 🟡 Bucket Sort: Distribute elements into buckets, sort each bucket. O(n) average.
- All are non-comparison sorts — break the O(n log n) barrier!

```cpp
// Counting Sort snippet
vector<int> cnt(maxVal+1, 0);
for(int x : arr) cnt[x]++;
for(int i = 1; i <= maxVal; i++) cnt[i] += cnt[i-1]; // prefix
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Sorting/07_Heap_Sort.cpp`

```cpp file="Sorting/07_Heap_Sort.cpp"
```

## 📏 SUBARRAY & RANGE

### 7. Kadane's Algorithm

**Theory:** Find maximum sum contiguous subarray. At each index, decide: extend previous subarray or start fresh. Track running sum and global max.

- Time: O(n) | Space: O(1)

```cpp
int cur = arr[0], best = arr[0];
for(int i = 1; i < n; i++) {
    cur = max(arr[i], cur + arr[i]);
    best = max(best, cur);
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Array/Exercises/04_kadanes_algorithm.cpp`

```cpp file="Array/Exercises/04_kadanes_algorithm.cpp"
```

#### 🎤 Interview Q&A

**❓ How do you return the indices of the maximum subarray, and what about a circular array?**

When the running sum is started again at i, remember i as a possible start; when a new best appears, save start and end. For a circular array the best subarray either does not wrap, which is normal Kadane, or it wraps, and then the part left out is a minimum subarray in the middle, so its sum is total − minimum subarray. The answer is the larger of the two. If all numbers are negative, the second formula gives the empty subarray with sum 0, so in that case return the normal Kadane result.

### 8. Sliding Window

**Theory:** Maintain a window [l, r] over the array. Expand right to add elements, shrink left to remove. Avoids recomputing from scratch — carries forward state.

- Time: O(n) | Space: O(1) or O(k)

```cpp
// Fixed window of size k — max sum
int sum = 0;
for(int i = 0; i < k; i++) sum += arr[i];
int best = sum;
for(int i = k; i < n; i++) {
    sum += arr[i] - arr[i-k];
    best = max(best, sum);
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Array/Exercises/05_sliding_window.cpp`

```cpp file="Array/Exercises/05_sliding_window.cpp"
```

### 9. Prefix Sum

**Theory:** Precompute cumulative sums so any range sum [l, r] is answered in O(1). pre[i] = sum of first i elements. Range sum = pre[r] - pre[l-1].

- Build: O(n) | Query: O(1)

```cpp
vector<int> pre(n+1, 0);
for(int i = 0; i < n; i++) pre[i+1] = pre[i] + arr[i];
// Query [l,r] (0-indexed):
int rangeSum = pre[r+1] - pre[l];
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Array/Exercises/06_prefix_sum.cpp`

```cpp file="Array/Exercises/06_prefix_sum.cpp"
```

### 10. Difference Array

**Theory:** For range update (add v to all elements from l to r): mark +v at l and -v at r+1. Then take prefix sum to get final array. Turns O(n) updates into O(1).

- Update: O(1) | Reconstruct: O(n)

```cpp
vector<int> diff(n+1, 0);
// Add v to [l, r]:
diff[l] += v;
diff[r+1] -= v;
// Reconstruct:
for(int i = 1; i < n; i++) diff[i] += diff[i-1];
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Array/Exercises/07_difference_array.cpp`

```cpp file="Array/Exercises/07_difference_array.cpp"
```

#### 🎤 Interview Q&A

**❓ When is a difference array better than a segment tree?**

When all range updates come first and the values are read afterwards. Adding v to [l, r] is just diff[l] += v and diff[r+1] −= v, O(1), and one prefix-sum pass gives the final array. With Q updates the total is O(N + Q). If updates and queries are mixed, every query would need a new pass, so a Fenwick tree over the difference array is better, with O(log N) for both.

### 11. Mo's Algorithm

**Theory:** Offline range query algorithm. Sort queries cleverly (by block of L, then by R). Expand/shrink [curL, curR] to answer each query by moving pointers. Avoids redundant recomputation across queries.

- Time: O((n + q)√n) | Needs offline queries

```cpp
// Block size = sqrt(n)
int block = sqrt(n);
sort(queries.begin(), queries.end(), [&](auto& a, auto& b){
    int ba = a.l/block, bb = b.l/block;
    if(ba != bb) return ba < bb;
    return (ba & 1) ? a.r > b.r : a.r < b.r; // zigzag opt
});
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Array/Exercises/08_mos_algorithm.cpp`

```cpp file="Array/Exercises/08_mos_algorithm.cpp"
```

#### 🎤 Interview Q&A

**❓ How does Mo's algorithm get O((N + Q)·√N)?**

All queries must be known in advance. Sort them by the block of the left end, and inside a block by the right end. The current window is moved element by element. Within one block the right end only moves forward, so at most N steps per block and N·√N for all blocks. The left end moves at most √N per query, so Q·√N in total. It needs add and remove operations in about O(1). Changing the direction of the right end in every second block saves about half of the movement.

## 🔤 STRING ALGORITHMS (Array-based)

### 12. Suffix Array

**Theory:** A sorted array of all suffixes of a string. Built efficiently in O(n log n). Used for pattern matching, LCP queries, string problems.

- Think of it as: indices sorted by their suffix lexicographically.

```cpp
// Conceptually (naive O(n² log n)):
vector<int> sa(n);
iota(sa.begin(), sa.end(), 0);
sort(sa.begin(), sa.end(), [&](int a, int b){
    return s.substr(a) < s.substr(b);
});
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Array/Exercises/09_suffix_array.cpp`

```cpp file="Array/Exercises/09_suffix_array.cpp"
```

### 13. Suffix Tree

**Theory:** A compressed trie of all suffixes. Each edge represents a substring. Allows O(m) pattern search (m = pattern length). More powerful but harder to implement than suffix array.

- Used in: LCS, pattern matching, palindromes
- 💡 In competitive programming, suffix array + LCP is preferred over suffix tree

No short snippet — construction (Ukkonen's) is complex. Conceptually: insert all suffixes into a compressed trie.

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/String/25_suffix_tree.cpp`

```cpp file="String/25_suffix_tree.cpp"
```

## 📐 GEOMETRY / INTERVALS

### 14. Line Sweep

**Theory:** Imagine a vertical line sweeping left to right across the plane. Process events (start/end points) in sorted order. Used for interval problems, area union, closest pair.

- Time: O(n log n)

```cpp
// Interval scheduling / overlap detection
vector<pair<int,int>> events;
for(auto& [l,r] : intervals) {
    events.push_back({l, 1});   // start
    events.push_back({r, -1});  // end
}
sort(events.begin(), events.end());
int active = 0, maxOverlap = 0;
for(auto& [x, t] : events)
    maxOverlap = max(maxOverlap, active += t);
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Array/Exercises/10_line_sweep.cpp`

```cpp file="Array/Exercises/10_line_sweep.cpp"
```

### 15. Merge Intervals

**Theory:** Sort intervals by start time. If current interval overlaps with previous (cur.start ≤ prev.end), merge them by extending end. Otherwise push as new interval.

- Time: O(n log n)

```cpp
sort(v.begin(), v.end());
vector<pair<int,int>> res;
for(auto [l, r] : v) {
    if(!res.empty() && l <= res.back().second)
        res.back().second = max(res.back().second, r);
    else res.push_back({l, r});
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Array/Exercises/11_merge_intervals.cpp`

```cpp file="Array/Exercises/11_merge_intervals.cpp"
```

## 👆 TWO POINTERS

### 16. Two Sum / Remove Duplicates

**Theory:** Use two indices (usually l and r or i and j) moving toward each other or in same direction. Eliminates need for nested loops. Works best on sorted arrays.

```cpp
// Two Sum in sorted array
int l = 0, r = n-1;
while(l < r) {
    int s = arr[l] + arr[r];
    if(s == target) return {l, r};
    else if(s < target) l++;
    else r--;
}
```

```cpp
// Remove duplicates (in-place)
int j = 0;
for(int i = 1; i < n; i++)
    if(arr[i] != arr[j]) arr[++j] = arr[i];
// new length = j+1
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Array/Exercises/12_two_pointers_two_sum.cpp`

```cpp file="Array/Exercises/12_two_pointers_two_sum.cpp"
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Array/Exercises/13_two_pointers_remove_duplicates.cpp`

```cpp file="Array/Exercises/13_two_pointers_remove_duplicates.cpp"
```

### 17. Trapping Rain Water

**Theory:** For each bar, water it can hold = min(maxLeft, maxRight) - its height. Precompute left max and right max arrays, then compute water at each index. Two pointer approach avoids extra space.

- Time: O(n) | Space: O(1) with two pointers

```cpp
int l = 0, r = n-1, lmax = 0, rmax = 0, water = 0;
while(l < r) {
    if(arr[l] < arr[r]) {
        lmax = max(lmax, arr[l]);
        water += lmax - arr[l++];
    } else {
        rmax = max(rmax, arr[r]);
        water += rmax - arr[r--];
    }
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Array/Exercises/14_trapping_rain_water.cpp`

```cpp file="Array/Exercises/14_trapping_rain_water.cpp"
```

#### 🎤 Interview Q&A

**❓ Why is the two-pointer solution for rain water correct?**

Water above bar i is min(highest on the left, highest on the right) − height[i]. Keep leftMax and rightMax for the parts already seen. If leftMax < rightMax, then the true right maximum for the left pointer is at least rightMax, so the minimum is leftMax, and the water at the left pointer is known without seeing the middle. Then move that pointer. The other case is symmetric. This uses O(N) time and O(1) space, while the prefix-maximum arrays need O(N) space.

## 🎲 MISCELLANEOUS

### 18. Boyer-Moore Voting Algorithm

**Theory:** Find majority element (appears > n/2 times). Maintain a candidate and a count. When count hits 0, switch candidate. The true majority element always survives cancellation.

- Time: O(n) | Space: O(1) 🏆

```cpp
int cand = arr[0], cnt = 1;
for(int i = 1; i < n; i++) {
    if(arr[i] == cand) cnt++;
    else if(--cnt == 0) cand = arr[i], cnt = 1;
}
// cand is the majority element
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Array/Exercises/15_boyer_moore_voting.cpp`

```cpp file="Array/Exercises/15_boyer_moore_voting.cpp"
```

#### 🎤 Interview Q&A

**❓ Why does Boyer-Moore voting work, and why is a second pass needed?**

Pair each occurrence of the candidate with one different element and remove both. A value that appears more than N/2 times cannot be removed completely, so it is the final candidate. If no such value exists, the algorithm still returns some candidate, so a second pass must count it. For elements that appear more than N/3 times, keep two candidates and two counters, since there can be at most two of them.

### 19. Dutch National Flag

**Theory:** Sort array of 0s, 1s, 2s in one pass. Three pointers: lo, mid, hi. 0s go left, 2s go right, 1s stay in middle.

- Time: O(n) | Space: O(1)

```cpp
int lo = 0, mid = 0, hi = n-1;
while(mid <= hi) {
    if(arr[mid] == 0) swap(arr[lo++], arr[mid++]);
    else if(arr[mid] == 1) mid++;
    else swap(arr[mid], arr[hi--]);
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Array/Exercises/16_dutch_national_flag.cpp`

```cpp file="Array/Exercises/16_dutch_national_flag.cpp"
```

### 20. Fisher-Yates Shuffle

**Theory:** Generate a uniformly random permutation in O(n). For each position i from n-1 down to 1, swap with a random index j ≤ i. Every permutation is equally likely.

- Time: O(n) | Space: O(1)

```cpp
for(int i = n-1; i > 0; i--) {
    int j = rand() % (i+1);
    swap(arr[i], arr[j]);
}
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Array/Exercises/17_fisher_yates_shuffle.cpp`

```cpp file="Array/Exercises/17_fisher_yates_shuffle.cpp"
```

### 21. Quickselect

**Theory:** Find k-th smallest element without full sorting. Use Quick Sort's partition — after partitioning, pivot is at its final position. Recurse only on the relevant half.

- Time: O(n) avg, O(n²) worst | Space: O(1)

```cpp
// After partition, pivot is at index p:
if(p == k) return arr[p];
else if(p < k) quickselect(arr, p+1, hi, k);
else quickselect(arr, lo, p-1, k);
```

**💻 Full program** (the same file as in the code folder)

> 📁 `DSA Patterns/Array/Exercises/18_quickselect_kth_smallest.cpp`

```cpp file="Array/Exercises/18_quickselect_kth_smallest.cpp"
```

#### 🎤 Interview Q&A

**❓ Quickselect or a heap for the K-th largest element?**

Quickselect partitions like quick sort but continues only in the part that contains position K. The expected work is N + N/2 + N/4 + … = O(N), with O(1) extra space, but the worst case is O(N²) unless the pivot is random or chosen by median of medians, and it changes the array. A min-heap of size K takes O(N log K) and O(K) memory, never changes the input and works on a stream. So I use quickselect for a single query in memory and a heap for streams or small K.

## 🗺️ Quick Reference Cheatsheet

| Algorithm | Time | Key Idea |
|---|---|---|
| Linear Search | O(n) | Sequential scan |
| Binary Search | O(log n) | Halve search space |
| Kadane's | O(n) | Extend or restart |
| Sliding Window | O(n) | Carry state forward |
| Prefix Sum | O(1) query | Precompute cumulative |
| Difference Array | O(1) update | Mark + reconstruct |
| Mo's | O((n+q)√n) | Sorted offline queries |
| Boyer-Moore | O(n) | Cancellation trick |
| Dutch Flag | O(n) | 3-pointer partition |
| Quickselect | O(n) avg | Partial partition |

