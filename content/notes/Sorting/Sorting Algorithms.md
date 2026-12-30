# 📘 Sorting Algorithms — Theory and Programs

> 🎯 After these notes you can compare 17 sorting algorithms by time, space and stability, code the important ones, and choose the right one for a given input.

> ⚠️ Corrected in this edition: The insertion sort step inside Tim sort was commented out in the old version. It is active again.

## 🗺️ Roadmap

```mermaid
flowchart TD
  A["What is the input like?"] --> B["Small or nearly sorted: insertion"]
  A --> C["General: quick, merge, heap"]
  A --> D["Small integer range: counting, radix, pigeonhole"]
  A --> E["Values 1..n: cyclic"]
  A --> F["Only 3 values: Dutch flag"]
  C --> G["Library: Intro sort, Tim sort"]
```

## 1. 🔀 Bubble Sort

**Theory:** Repeatedly compare adjacent elements and swap if out of order. After each pass, the largest unsorted element "bubbles up" to its correct position. Optimized with an early exit flag — if no swaps in a pass, array is already sorted.

**Pseudocode:**

```text
for i = 0 to n-1:
    swapped = false
    for j = 0 to n-i-2:
        if arr[j] > arr[j+1]: swap, swapped=true
    if not swapped: break
```

```cpp
void bubbleSort(vector<int>& a) {
    int n = a.size();
    for(int i = 0; i < n-1; i++) {
        bool swapped = false;
        for(int j = 0; j < n-i-1; j++)
            if(a[j] > a[j+1]) { swap(a[j], a[j+1]); swapped = true; }
        if(!swapped) break;
    }
}
```

| Case | Time | Space |
|---|---|---|
| Best (sorted) | O(n) | O(1) |
| Average | O(n²) | O(1) |
| Worst | O(n²) | O(1) |

> 📁 Runnable file: `DSA Patterns/Sorting/01_Bubble_Sort.cpp`

## 2. 🎯 Selection Sort

**Theory:** Divide array into sorted and unsorted parts. In each pass, find the minimum element from the unsorted part and swap it to the front of unsorted section. Simple but always O(n²) — no early exit possible.

```cpp
void selectionSort(vector<int>& a) {
    int n = a.size();
    for(int i = 0; i < n-1; i++) {
        int minIdx = i;
        for(int j = i+1; j < n; j++)
            if(a[j] < a[minIdx]) minIdx = j;
        swap(a[i], a[minIdx]);
    }
}
```

| Case | Time | Space |
|---|---|---|
| All cases | O(n²) | O(1) |

> ⚠️ Not stable by default. Minimum swaps among all O(n²) sorts — O(n) swaps total.

> 📁 Runnable file: `DSA Patterns/Sorting/02_Selection_Sort.cpp`

## 3. 🃏 Insertion Sort

**Theory:** Build sorted array one element at a time. Take element, shift all larger sorted elements right, insert in correct position. Like sorting playing cards in hand. Excellent for small/nearly sorted arrays.

```cpp
void insertionSort(vector<int>& a) {
    int n = a.size();
    for(int i = 1; i < n; i++) {
        int key = a[i], j = i-1;
        while(j >= 0 && a[j] > key) { a[j+1] = a[j]; j--; }
        a[j+1] = key;
    }
}
```

| Case | Time | Space |
|---|---|---|
| Best (sorted) | O(n) | O(1) |
| Average | O(n²) | O(1) |
| Worst (reversed) | O(n²) | O(1) |

✅ Stable. O(n) comparisons on nearly sorted. Used inside TimSort and IntroSort.

> 📁 Runnable file: `DSA Patterns/Sorting/03_Insertion_Sort.cpp`

## 4. 🐚 Shell Sort

**Theory:** Generalization of insertion sort. Instead of comparing adjacent elements, compare elements gap apart. Reduce gap each pass (Knuth sequence: gap = gap/3+1, or gap/2). Elements get "almost sorted" before final insertion sort pass. Gap sequence determines complexity.

```cpp
void shellSort(vector<int>& a) {
    int n = a.size();
    for(int gap = n/2; gap > 0; gap /= 2)
        for(int i = gap; i < n; i++) {
            int temp = a[i], j = i;
            while(j >= gap && a[j-gap] > temp) { a[j] = a[j-gap]; j -= gap; }
            a[j] = temp;
        }
}
```

| Gap Sequence | Time |
|---|---|
| n/2 (Shell's) | O(n²) worst |
| Knuth (3^k-1)/2 | O(n^1.5) |
| Ciura | O(n^1.25) approx |

> 📁 Runnable file: `DSA Patterns/Sorting/04_Shell_Sort.cpp`

## 5. ⚡ Merge Sort 🔥

**Theory:** Classic divide and conquer. Split array in half recursively until single elements (base case). Then merge two sorted halves into one sorted array. Stable, consistent O(n log n). Preferred for linked lists and external sorting.

```cpp
void merge(vector<int>& a, int l, int m, int r) {
    vector<int> tmp(r-l+1);
    int i=l, j=m+1, k=0;
    while(i<=m && j<=r) tmp[k++] = a[i]<=a[j] ? a[i++] : a[j++];
    while(i<=m) tmp[k++] = a[i++];
    while(j<=r) tmp[k++] = a[j++];
    for(int x=0;x<k;x++) a[l+x] = tmp[x];
}
void mergeSort(vector<int>& a, int l, int r) {
    if(l >= r) return;
    int m = l + (r-l)/2;
    mergeSort(a, l, m);
    mergeSort(a, m+1, r);
    merge(a, l, m, r);
}
```

| Case | Time | Space |
|---|---|---|
| All cases | O(n log n) | O(n) |

### 🌳 Merge Sort Recursive Tree (n=8)

```text
                    [0..7]
                 /          \
           [0..3]            [4..7]
          /      \          /      \
       [0..1]  [2..3]   [4..5]  [6..7]
       /   \   /   \    /   \    /   \
      [0] [1] [2] [3] [4] [5] [6] [7]
```

Tree has log₂n levels, each level does O(n) merge work → O(n log n) total. Every single element is a sorted array of size 1. Merging happens bottom-up.

### 🤔 Merge Sort TC Analysis (Common Doubt)

**Recurrence:** T(n) = 2T(n/2) + O(n)

```text
Level 0:  1 call  of size n    → n work
Level 1:  2 calls of size n/2  → n/2 + n/2 = n work
Level 2:  4 calls of size n/4  → 4×(n/4) = n work
...
Level k:  2^k calls of size n/2^k → n work per level
```

Total levels = log₂n → Total = n × log₂n = O(n log n)

> ❓ Doubt: "Isn't dividing already O(log n), why multiply by n?" Dividing is free (just index math). The merge step at each level touches all n elements. So it's n work × log n levels.

> ❓ Doubt: "Best case should be faster?" No — merge sort always splits and merges regardless of input order. That's why all cases are Θ(n log n).

> 📁 Runnable file: `DSA Patterns/Sorting/05_Merge_Sort.cpp`

### 🎤 Interview Q&A

**❓ When is merge sort better than quick sort?**

When stability is needed, when the worst case must be O(N log N), for linked lists and for data that does not fit into memory. In a linked list merging only changes pointers, so no extra array is needed, while quick sort loses its cache advantage. For external sorting we sort chunks that fit in memory and merge them with a heap. For arrays in memory quick sort is usually faster, because it works in place and has good cache behaviour, while merge sort needs O(N) extra space. The merge step also counts inversions for free.

## 6. ⚡ Quick Sort 🔥

**Theory:** Divide and conquer. Choose a pivot, partition array so all elements < pivot are left, all > pivot are right. Recursively sort both sides. Pivot ends at its correct final position. In-place, cache-friendly, fastest in practice.

**Lomuto Partition (simple):**

```cpp
int partition(vector<int>& a, int l, int r) {
    int pivot = a[r], i = l-1;
    for(int j = l; j < r; j++)
        if(a[j] <= pivot) swap(a[++i], a[j]);
    swap(a[i+1], a[r]);
    return i+1;
}
```

Hoare Partition (optimal, fewer swaps):

```cpp
int partition(vector<int>& a, int l, int r) {
    int pivot = a[l+(r-l)/2], i=l-1, j=r+1;
    while(true) {
        while(a[++i] < pivot);
        while(a[--j] > pivot);
        if(i >= j) return j;
        swap(a[i], a[j]);
    }
}
void quickSort(vector<int>& a, int l, int r) {
    if(l >= r) return;
    int p = partition(a, l, r);
    quickSort(a, l, p);
    quickSort(a, p+1, r);
}
```

| Case | Time | Space (stack) |
|---|---|---|
| Best | O(n log n) | O(log n) |
| Average | O(n log n) | O(log n) |
| Worst (sorted input) | O(n²) | O(n) |

### 🌳 Quick Sort Recursive Tree

**Best Case (balanced pivot):**

```text
              [0..7]  pivot=mid
            /          \
        [0..3]          [4..7]
       /      \         /     \
    [0..1]  [2..3]  [4..5]  [6..7]
    /  \    /  \    /  \    /  \
  [0] [1] [2] [3] [4] [5] [6] [7]
```

log n levels × n work per level = O(n log n)

**Worst Case (always min/max pivot):**

```text
[0..7]  pivot=last
  \
  [0..6]  pivot=last
    \
    [0..5]
      \
      [0..4]
        \
        [0..3]  ...
```

n levels × n work per level = O(n²) — degenerates to a linked list!

### 🤔 Quick Sort TC Analysis (Common Doubt)

**Recurrence (Best):** T(n) = 2T(n/2) + O(n) → O(n log n) Recurrence (Worst): T(n) = T(n-1) + O(n) → O(n²)

> ❓ Doubt: "Average case is O(n log n) even with bad pivots sometimes?" Yes! Even if some splits are 10%-90%, as long as it's a constant ratio split, it's O(n log n). Only truly degenerate (1 vs n-1 split every time) gives O(n²).

> ❓ Doubt: "Why is worst case O(n²)?" Sum = n + (n-1) + (n-2) + ... + 1 = n(n+1)/2 = O(n²)

> ❓ Doubt: "How to avoid worst case?" 3 fixes:

- Random pivot: swap(a[l + rand()%(r-l+1)], a[r]) before partition
- Median of 3: pick median of a[l], a[mid], a[r] as pivot
- 3-way partition: handles duplicate elements (Dutch National Flag)

3-Way Quick Sort (for duplicates):

```cpp
void quickSort3(vector<int>& a, int l, int r) {
    if(l >= r) return;
    int lt=l, gt=r, i=l, pivot=a[l];
    while(i <= gt) {
        if(a[i]<pivot) swap(a[lt++],a[i++]);
        else if(a[i]>pivot) swap(a[i],a[gt--]);
        else i++;
    }
    // a[lt..gt] all == pivot, already sorted
    quickSort3(a, l, lt-1);
    quickSort3(a, gt+1, r);
}
```

> 📁 Runnable file: `DSA Patterns/Sorting/06_Quick_Sort.cpp`

### 🎤 Interview Q&A

**❓ What makes quick sort O(N²), and how do real libraries prevent it?**

It happens when the partition is very uneven at every step: a first-element pivot on sorted input, or many equal values with the Lomuto scheme. Then the depth is N. A random pivot or the median of three makes this very unlikely, and three-way partitioning handles equal values, so an array of identical elements takes O(N). `std::sort` uses intro sort: it watches the recursion depth and changes to heap sort when it exceeds about 2·log N, so the worst case is O(N log N). Recursing only into the smaller part keeps the stack at O(log N).

**❓ Lomuto or Hoare partition?**

Lomuto uses one scan and puts the pivot at its final index, so it is easy to remember and fits quickselect. Hoare uses two pointers moving towards each other and does about three times fewer swaps. It returns a border, not the pivot position, so the recursion must be on [l, p] and [p+1, r]. Using Lomuto's recursion with Hoare's partition is a common bug that loses elements.

## 7. 🏔️ Heap Sort

**Theory:** Build a max-heap from the array (heapify). Repeatedly extract the max (root), place at end, reduce heap size, heapify again. In-place, guaranteed O(n log n), but poor cache performance → slower than quicksort in practice.

```cpp
void heapify(vector<int>& a, int n, int i) {
    int largest=i, l=2*i+1, r=2*i+2;
    if(l<n && a[l]>a[largest]) largest=l;
    if(r<n && a[r]>a[largest]) largest=r;
    if(largest!=i) { swap(a[i],a[largest]); heapify(a,n,largest);
}
}
void heapSort(vector<int>& a) {
    int n=a.size();
    for(int i=n/2-1; i>=0; i--) heapify(a,n,i); // build heap
    for(int i=n-1; i>0; i--) { swap(a[0],a[i]); heapify(a,i,0); }
}
```

| Case | Time | Space |
|---|---|---|
| All cases | O(n log n) | O(1) |

> ⚠️ Not stable. Build heap = O(n), not O(n log n) (heapify from bottom-up).

> 📁 Runnable file: `DSA Patterns/Sorting/07_Heap_Sort.cpp`

## 8. 🧮 Counting Sort

**Theory:** Non-comparison sort. Count occurrences of each value, compute prefix sums to find positions, place elements. O(n+k) where k = value range. Only works for integer keys in known range.

```cpp
void countingSort(vector<int>& a) {
    int maxVal = *max_element(a.begin(), a.end());
    vector<int> cnt(maxVal+1, 0), out(a.size());
    for(int x : a) cnt[x]++;
    for(int i=1; i<=maxVal; i++) cnt[i]+=cnt[i-1]; // prefix sum
    for(int i=a.size()-1; i>=0; i--) out[--cnt[a[i]]]=a[i]; // stable
    a = out;
}
```

| Case | Time | Space |
|---|---|---|
| All cases | O(n+k) | O(n+k) |

✅ Stable. Efficient when k = O(n). Bad when k >> n.

> 📁 Runnable file: `DSA Patterns/Sorting/08_Counting_Sort.cpp`

## 9. 🪣 Bucket Sort

**Theory:** Distribute elements into buckets based on value range, sort each bucket (insertion sort), concatenate. Assumes uniform distribution. O(n) average for uniform data.

```cpp
void bucketSort(vector<float>& a) {
    int n=a.size();
    vector<vector<float>> buckets(n);
    for(float x : a) buckets[(int)(n*x)].push_back(x);
    for(auto& b : buckets) sort(b.begin(), b.end()); // insertion sort inside
    int i=0;
    for(auto& b : buckets) for(float x : b) a[i++]=x;
}
```

| Case | Time | Space |
|---|---|---|
| Best/Average (uniform) | O(n+k) | O(n+k) |
| Worst (all in one bucket) | O(n²) | O(n) |

> 📁 Runnable file: `DSA Patterns/Sorting/09_Bucket_Sort.cpp`

## 10. 🔢 Radix Sort

**Theory:** Sort digit by digit from least significant to most significant (LSD). Use stable sort (counting sort) at each digit level. Avoids comparisons entirely. O(d·n) where d = number of digits.

```cpp
void countSortByDigit(vector<int>& a, int exp) {
    int n=a.size(); vector<int> out(n); int cnt[10]={};
    for(int x:a) cnt[(x/exp)%10]++;
    for(int i=1;i<10;i++) cnt[i]+=cnt[i-1];
    for(int i=n-1;i>=0;i--) out[--cnt[(a[i]/exp)%10]]=a[i];
    a=out;
}
void radixSort(vector<int>& a) {
    int maxVal=*max_element(a.begin(),a.end());
    for(int exp=1; maxVal/exp>0; exp*=10) countSortByDigit(a,exp);
}
```

| Case | Time | Space |
|---|---|---|
| All cases | O(d·(n+k)) | O(n+k) |

d = digits, k = base (10). For 32-bit ints, d=10, very fast.

> 📁 Runnable file: `DSA Patterns/Sorting/10_Radix_Sort.cpp`

### 🎤 Interview Q&A

**❓ How can radix sort beat the O(N log N) lower bound?**

The lower bound is for algorithms that only compare elements. A comparison tree needs N! leaves and therefore at least log₂(N!) ≈ N log N depth. Radix sort never compares: it uses digits as array indices. With d digits and base b it takes O(d·(N + b)). For 32-bit integers with base 256 that is four passes. Each pass must be a stable counting sort, because it must keep the order created by the lower digits. For long keys or few elements, comparison sorts win.

## 11. 🕊️ Pigeonhole Sort

**Theory:** Special case of counting sort for when range k ≈ n. Create "pigeonholes" (buckets of size 1) for each value. Place each element in its hole, then collect. O(n+range).

```cpp
void pigeonholeSort(vector<int>& a) {
    int mn=*min_element(a.begin(),a.end());
    int mx=*max_element(a.begin(),a.end());
    int range=mx-mn+1;
    vector<vector<int>> holes(range);
    for(int x:a) holes[x-mn].push_back(x);
    int i=0;
    for(auto& h:holes) for(int x:h) a[i++]=x;
}
```

| Case | Time | Space |
|---|---|---|
| All cases | O(n+range) | O(n+range) |

> 📁 Runnable file: `DSA Patterns/Sorting/11_Pigeonhole_Sort.cpp`

## 12. 🎪 Bitonic Sort

**Theory:** Parallel sorting algorithm. Build a bitonic sequence (first increasing then decreasing), then sort it. Designed for parallel hardware. Recursively create bitonic sequences and merge them. O(log²n) parallel steps, O(n log²n) total comparisons.

```cpp
void compAndSwap(vector<int>& a, int i, int j, bool asc) {
    if(asc && a[i]>a[j] || !asc && a[i]<a[j]) swap(a[i],a[j]);
}
void bitonicMerge(vector<int>& a, int l, int cnt, bool asc) {
    if(cnt>1) {
        int k=cnt/2;
        for(int i=l;i<l+k;i++) compAndSwap(a,i,i+k,asc);
        bitonicMerge(a,l,k,asc); bitonicMerge(a,l+k,k,asc);
    }
}
void bitonicSort(vector<int>& a, int l, int cnt, bool asc) {
    if(cnt>1) {
        int k=cnt/2;
        bitonicSort(a,l,k,true); bitonicSort(a,l+k,k,false);
        bitonicMerge(a,l,cnt,asc);
    }
}
```

| Case | Time | Space |
|---|---|---|
| All cases | O(n log²n) | O(log²n) |

> ⚠️ Requires n = power of 2. Great for GPU/parallel sorting.

> 📁 Runnable file: `DSA Patterns/Sorting/12_Bitonic_Sort.cpp`

## 13. 🔄 Cyclic Sort

**Theory:** For arrays containing numbers in range [0, n-1] or [1, n]. Place each element at its correct index directly. O(n) time, O(1) space. Great for finding missing/duplicate numbers.

```cpp
void cyclicSort(vector<int>& a) {
    int i=0, n=a.size();
    while(i < n) {
        int correct = a[i]; // if 1-indexed: a[i]-1
        if(a[i] != a[correct]) swap(a[i], a[correct]);
        else i++;
    }
}
```

| Case | Time | Space |
|---|---|---|
| All cases | O(n) | O(1) |

✅ Best for range [0,n-1] or [1,n]. Direct application to "find missing number" problems.

> 📁 Runnable file: `DSA Patterns/Sorting/13_Cyclic_Sort.cpp`

## 14. 🎼 DNF Sort (Dutch National Flag)

**Theory:** Dijkstra's 3-way partition. Sort array with 3 distinct values (0,1,2) in O(n). Maintain 3 regions: [0..low-1] = 0s, [low..mid-1] = 1s, [high+1..n-1] = 2s. Single pass.

```cpp
void dnfSort(vector<int>& a) {
    int low=0, mid=0, high=a.size()-1;
    while(mid <= high) {
        if(a[mid]==0) swap(a[low++],a[mid++]);
        else if(a[mid]==1) mid++;
        else swap(a[mid],a[high--]);
    }
}
```

| Case | Time | Space |
|---|---|---|
| All cases | O(n) | O(1) |

✅ Single pass. Also the core of 3-way QuickSort partition.

> 📁 Runnable file: `DSA Patterns/Sorting/14_Dutch_National_Flag.cpp`

## 15. 🐦 Tim Sort

**Theory:** Hybrid of Merge Sort + Insertion Sort. Divide array into small runs (size 32-64), sort each with insertion sort, merge runs using merge sort. Exploits natural runs (already sorted subsequences) in real data. Default sort in Python and Java.

```cpp
const int RUN = 32;
void timSort(vector<int>& a) {
    int n=a.size();
    // Sort individual runs with insertion sort
    for(int i=0;i<n;i+=RUN) {
        int end=min(i+RUN-1, n-1);
        for(int j=i+1;j<=end;j++) {        // insertion sort on [i, end]
            int key=a[j], k=j-1;
            while(k>=i && a[k]>key) { a[k+1]=a[k]; k--; }
            a[k+1]=key;
        }
    }
    // Merge runs
    for(int size=RUN; size<n; size*=2)
        for(int l=0; l<n; l+=2*size) {
            int m=min(l+size-1, n-1);
            int r=min(l+2*size-1, n-1);
            if(m<r) merge(a,l,m,r);
        }
}
```

| Case | Time | Space |
|---|---|---|
| Best (sorted runs) | O(n) | O(n) |
| Average/Worst | O(n log n) | O(n) |

✅ Stable. Fastest in practice for real-world data.

> 📁 Runnable file: `DSA Patterns/Sorting/15_Tim_Sort.cpp`

## 16. 🃏 Intro Sort

**Theory:** Hybrid of QuickSort + HeapSort + InsertionSort. Starts with quicksort, switches to heapsort if recursion depth exceeds 2·log(n) (to avoid O(n²) worst case), uses insertion sort for small subarrays (≤16 elements). Used in C++ std::sort.

```cpp
void introSort(vector<int>& a, int l, int r, int depthLimit) {
    if(r-l < 16) { insertionSort(a,l,r); return; }
    if(depthLimit == 0) { heapSort(a,l,r); return; }
    int p = partition(a,l,r); // median-of-3 pivot
    introSort(a, l, p-1, depthLimit-1);
    introSort(a, p+1, r, depthLimit-1);
}
// Initial call: introSort(a, 0, n-1, 2*log2(n))
```

| Case | Time | Space |
|---|---|---|
| Best | O(n log n) | O(log n) |
| Average | O(n log n) | O(log n) |
| Worst | O(n log n) | O(log n) |

✅ Best of all worlds. This is literally std::sort.

> 📁 Runnable file: `DSA Patterns/Sorting/16_Intro_Sort.cpp`

### 🎤 Interview Q&A

**❓ What does stable mean, and when does it matter?**

A stable sort keeps equal keys in their original order. It matters when records are sorted by several keys one after another: sort by name, then stably by grade, and students with the same grade stay in name order. Merge, insertion, bubble, counting and Tim sort are stable; quick, heap, selection and shell sort are not. In C++ `std::sort` gives no guarantee and `std::stable_sort` does. If stability is needed with an unstable sort, add the original index as a second key.

## 17. 🤪 Bogo Sort

**Theory:** Randomly shuffle array until it happens to be sorted. Not a real algorithm — used for humour/teaching purposes. Expected O(n·n!) time.

```cpp
void bogoSort(vector<int>& a) {
    while(!is_sorted(a.begin(), a.end()))
        shuffle(a.begin(), a.end(), mt19937{random_device{}()});
}
```

| Case | Time |
|---|---|
| Best | O(n) |
| Average | O(n·n!) |
| Worst | O(∞) |

> 📁 Runnable file: `DSA Patterns/Sorting/17_Bogo_Sort.cpp`

## 📊 Master Comparison Table

| Sort | Best | Average | Worst | Space | Stable | Notes |
|---|---|---|---|---|---|---|
| Bubble | O(n) | O(n²) | O(n²) | O(1) | ✅ | Early exit |
| Selection | O(n²) | O(n²) | O(n²) | O(1) | ❌ | Min swaps |
| Insertion | O(n) | O(n²) | O(n²) | O(1) | ✅ | Best for small/nearly sorted |
| Shell | O(n logn) | O(n^1.5) | O(n²) | O(1) | ❌ | Gap dependent |
| Merge | O(n logn) | O(n logn) | O(n logn) | O(n) | ✅ | Consistent |
| Quick | O(n logn) | O(n logn) | O(n²) | O(logn) | ❌ | Fastest in practice |
| Heap | O(n logn) | O(n logn) | O(n logn) | O(1) | ❌ | Poor cache |
| Counting | O(n+k) | O(n+k) | O(n+k) | O(k) | ✅ | Integer only |
| Radix | O(dn) | O(dn) | O(dn) | O(n+k) | ✅ | Non- comparison |
| Bucket | O(n) | O(n+k) | O(n²) | O(n) | ✅ | Uniform data |
| Pigeonhole | O(n+r) | O(n+r) | O(n+r) | O(r) | ✅ | r=range |
| Bitonic | O(n log²n) | O(n log²n) | O(n log²n) | O(1) | ❌ | Parallel |
| Cyclic | O(n) | O(n) | O(n) | O(1) | ❌ | Range [0,n- 1] |
| DNF | O(n) | O(n) | O(n) | O(1) | ❌ | 3 values only |
| Tim | O(n) | O(n logn) | O(n logn) | O(n) | ✅ | Real world king |
| Intro | O(n logn) | O(n logn) | O(n logn) | O(logn) | ❌ | std::sort |
| Bogo | O(n) | O(n·n!) | O(∞) | O(1) | ❌ | 😂 |

## ⚡ Cheat Sheet

| Need | Use |
|---|---|
| Stable and guaranteed O(N log N) | Merge sort, `std::stable_sort` |
| Fast in memory, no stability | Quick / intro sort, `std::sort` |
| O(1) extra space and guaranteed O(N log N) | Heap sort |
| N ≤ 20 or nearly sorted | Insertion sort |
| Integers in a small range K | Counting sort, O(N + K) |
| Fixed-length integers or strings | Radix sort |
| Even distribution in [0, 1) | Bucket sort |
| Find a missing number in 1..N | Cyclic sort |
| K-th element only | Quickselect, average O(N) |

> 🔑 Comparison sorts cannot be faster than N log N. Always mention stability and extra space.

