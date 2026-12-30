# 📘 Arrays — Complete Theory

> 🎯 After these notes you can explain how arrays live in memory, why access is O(1), what cache locality means, and when to use prefix sums, two pointers, sliding windows and circular indexing.

## 🗺️ Roadmap

```mermaid
flowchart LR
  A["Contiguous memory"] --> B["O(1) access"]
  A --> C["Cache locality"]
  A --> D["O(n) insert / delete"]
  B --> E["Prefix sums"]
  B --> F["Two pointers"]
  F --> G["Sliding window"]
```

## 🧠 1. What IS an Array, Really?

At the hardware level, an array is a contiguous block of memory where each element occupies a fixed, equal amount of space.

When you declare int arr[5], the OS/runtime allocates 5 × 4 = 20 bytes of contiguous memory. The variable arr itself stores nothing but the base address — the address of the very first byte of that block.

This is the single most important idea in arrays. Everything else flows from it.

## 🔢 2. Why Does Indexing Start from 0, Not 1?

This is the most famous array question and most people give a shallow answer.

The real reason is pointer arithmetic.

To access element at index i, the CPU computes:

```text
address of arr[i] = base_address + (i × size_of_element)
```

If indexing started from 1, the formula would be:

```text
address = base_address + ((i - 1) × size_of_element)
```

That extra -1 subtraction happens every single memory access, billions of times per second. It's a wasted CPU instruction. Starting from 0 eliminates it entirely — the formula becomes beautifully direct.

Dijkstra's argument (1982): He also argued mathematically that 0-based indexing allows you to express a range [0, N) cleanly — the lower bound is inclusive, upper bound is exclusive. This avoids off-by-one issues in range notation. A range of N elements is simply [0, N).

**Historical note:** FORTRAN and MATLAB use 1-based indexing. Lua also. But they pay the arithmetic cost (or the compiler hides it). C made the hardware-efficient choice, and most languages followed.

## 📦 3. Stack vs Heap Arrays — Where Does the Memory Actually Live?

```text
int arr[5];          // Stack — fixed size, auto-freed, faster
int* arr = new int[5]; // Heap — dynamic size, manual/GC managed, slower
```

**Stack arrays:**

- Size must be known at compile time (in most cases)
- Automatically deallocated when the function returns
- Memory is contiguous and cache-friendly
- Stack size is limited (typically 1–8 MB), so large arrays here = stack overflow

**Heap arrays:**

- Size can be decided at runtime
- Persist until explicitly freed (C/C++) or garbage collected
- Same contiguous memory guarantee

> ⚠️ This is why int arr[10000000] inside main() might crash your program — you just blew the stack.

## ⚡ 4. Why is Array Access O(1)?

**Because of the formula:**

```text
address = base + index × element_size
```

This is a single arithmetic operation regardless of the array size. It doesn't matter if the array has 5 elements or 5 billion — the CPU computes the address in one step and fetches it.

This is called random access or direct access. It's the superpower of arrays.

### 🎤 Interview Q&A

**❓ Explain exactly why `arr[i]` is O(1).**

The array is one block, and all elements have the same size. So the address of element i is base + i × size, one multiplication and one addition, whatever i is. No other element is touched. A linked list has no such formula, because nodes are placed anywhere, and it must follow i pointers. O(1) does not mean that each access takes the same real time: a value in the L1 cache needs about 1 ns and a value in main memory about 100 ns, which is why the order of access matters.

## 🧩 5. Cache Locality — The Hidden Superpower of Arrays

Modern CPUs don't fetch one element at a time. They fetch a cache line — typically 64 bytes — at once.

When you access arr[0], the CPU automatically loads arr[0] through roughly arr[15] (for int) into L1 cache. So arr[1], arr[2]... are already waiting in cache.

This is called spatial locality and it's why arrays are blazing fast in practice, even when Big-O says they're the same as a linked list for some operations.

A linked list node at address X points to the next node at some random address Y — no cache warmup, constant cache misses. This is why array-based code is often 5–10x faster than linked list code in practice, even with the same asymptotic complexity.

## 🔄 6. Static vs Dynamic Arrays

**Static Array:** Fixed size. int arr[10] — you get exactly 10 slots, no more.

**Dynamic Array:** (like vector in C++, ArrayList in Java, list in Python) — resizes automatically.

How does dynamic resizing work?

When the array is full and you push a new element:

1. Allocate a new block of memory, typically 2× the current size
2. Copy all existing elements to the new block — O(n)
3. Insert the new element
4. Free the old block

Why double the size? This gives amortized O(1) insertions.

**The math:** If you insert n elements, you copy at most 1 + 2 + 4 + 8 + ... + n elements total = 2n - 1 copies for n insertions. That's O(1) amortized per insertion.

If you only grew by 1 each time, you'd do 1 + 2 + 3 + ... + n = O(n²) total copies.

**Growth factors in the wild:**

- C++ std::vector → 2× (GCC), 1.5× (MSVC)
- Java ArrayList → 1.5×
- Python list → \~1.125× (more nuanced formula)

> ⚠️ The tradeoff: Doubling wastes up to 50% memory. 1.5× wastes less but copies more often. The growth factor is a space-time tradeoff.

### 🎤 Interview Q&A

**❓ Why is `push_back` amortised O(1) when a resize copies everything?**

When the vector is full, it allocates a larger block, often twice as big, and moves all elements. Resizes happen at sizes 1, 2, 4, 8 and so on. The total number of moved elements after N insertions is 1 + 2 + 4 + … + N, less than 2N. Spread over N operations this is a constant per insertion. If the capacity grew by a fixed amount, the total would be O(N²). A single push_back may still take O(N), and it invalidates iterators and references, so I call reserve when the size is known.

## 🚧 7. Insertion and Deletion — Why Are They O(n)?

**Insertion at index i:** Every element from index i to n-1 must shift right by one. In the worst case (insert at index 0), you shift all n elements. O(n).

**Deletion at index i:** Every element from index i+1 to n-1 must shift left by one. O(n).

**Insertion/Deletion at the end:** O(1) — no shifting needed. This is why push\_back is fast.

> ⚠️ Corner question: What happens when you delete from the middle of a std::vector? It doesn't free memory — it just shifts elements and decrements the size. The capacity stays the same.

## 🧮 8. 2D Arrays — Row-Major vs Column-Major

A 2D array arr[3][4] is stored as a flat 1D block in memory.

Row-major (C, C++, Java, Python): Elements of the same row are stored contiguously.

```text
arr[0][0], arr[0][1], arr[0][2], arr[0][3],
arr[1][0], arr[1][1], ...
```

Column-major (Fortran, MATLAB, R): Elements of the same column are stored contiguously.

Why does this matter?

In C, iterating arr[i][j] with i as outer loop and j as inner loop is cache-friendly (row-major).

Swapping the loops — j outer, i inner — causes cache thrashing. Every inner-loop access jumps n elements forward in memory, blowing the cache line.

This can make matrix operations 5–10× slower just by swapping two loop variables. This is a real interview gotcha.

## 🔍 9. Edge Cases and Corner Cases Every CP Expert Knows

🔴 Off-by-one errors:

- Last valid index is n-1, not n
- A range [l, r] has r - l + 1 elements
- for (i = 0; i < n; i++) vs for (i = 0; i <= n; i++) — one of these is wrong in almost every context

🔴 Empty array:

- n = 0 — your algorithm must handle this. Does your loop run? Does your max variable have a valid initial value?

🔴 Single element array:

- n = 1 — many two-pointer, sliding window, or divide-and-conquer solutions break here

🔴 All elements identical:

- [5, 5, 5, 5, 5] — breaks naive majority element, Dutch National Flag, and many partition schemes

🔴 All elements negative:

- Max subarray with all negatives — is your answer 0 or the least negative number? Read the problem.

🔴 Integer overflow in index computation:

- Classic: mid = (lo + hi) / 2 overflows when lo + hi > INT\_MAX. Use lo + (hi - lo) / 2.

🔴 Negative indexing:

- arr[-1] in C/C++ is undefined behavior — it accesses memory before the array. In Python, it's a feature (wraps around).

🔴 Modifying an array while iterating:

- Shifting elements during deletion inside a loop will cause you to skip elements

## 🌀 10. Prefix Sums — The Most Fundamental Array Technique

Given array a, define prefix[i] = a[0] + a[1] + ... + a[i-1] (with prefix[0] = 0).

**Then:** sum(l, r) = prefix[r+1] - prefix[l] — O(1) range sum after O(n) preprocessing.

Why does this work? Because prefix[r+1] includes the sum up to index r, and prefix[l] includes the sum up to index l-1. Subtracting cancels everything before index l.

**Intuition:** Think of prefix sums as water levels. The sum between two points is just the height difference.

**This single idea is the seed for:**

- Difference arrays
- 2D prefix sums
- Binary Indexed Trees (Fenwick Trees)
- Segment Trees

### 🎤 Interview Q&A

**❓ "Count subarrays with sum K." Why does sliding window fail and prefix sum work?**

Sliding window needs the sum to grow when the window grows. With negative numbers that is not true, so moving a pointer may skip answers. With prefix sums, a subarray (i, j] has sum K exactly when pre[j] − pre[i] = K. While scanning, I keep a hash map with the number of times each prefix sum has appeared and add count[pre − K] to the answer. The map starts with count[0] = 1 for subarrays that begin at index 0. That is O(N) time and O(N) space.

## 🎯 11. Why Array Problems Dominate DSA Interviews

Arrays are the most hardware-accurate data structure — they map directly to physical memory. Everything else (linked lists, trees, graphs) is an abstraction built on top.

Understanding arrays deeply means understanding:

- Memory addressing
- Cache behavior
- Pointer arithmetic
- Amortized analysis (via dynamic arrays)
- Index arithmetic (the root of binary search bugs)

## 📐 12. Important Mathematical Properties

**Sum of first n natural numbers:** n(n+1)/2 — crucial for O(n²) loop analysis

**Number of pairs in array of size n:** n(n-1)/2 — every pair (i, j) where i < j

**Number of subarrays:** n(n+1)/2 — subarray defined by its start and end index

**Number of subsets:** 2^n — each element is either in or out

**Number of subsequences:** Also 2^n — same logic as subsets, but ordered

## 🔁 13. Two Pointers — Why It Works

Two pointers reduce O(n²) pair-checking to O(n) by exploiting monotonicity.

If the array is sorted and arr[l] + arr[r] > target, moving r left can only decrease the sum. Moving l left would only increase it further (wrong direction). So we must move r. This is the key invariant.

The technique only works when the search space has a monotonic structure — sorting usually provides this.

## 🪟 14. Sliding Window — The Invariant Idea

A sliding window maintains a valid window [l, r] and slides it across the array.

**The key insight:** Instead of recomputing the window property from scratch every time (O(n) per window = O(n²) total), you add one element on the right and remove one on the left — O(1) update.

This works because the window property changes incrementally and predictably when you slide.

**Fixed-size window:** Both pointers move at the same rate. O(n).

**Variable-size window:** Right pointer always moves forward. Left pointer moves forward only when the window becomes invalid. Each pointer moves at most n steps → O(n) total.

### 🎤 Interview Q&A

**❓ Why is a sliding window O(N) even though it has a loop inside a loop?**

Both pointers only move to the right. The right pointer moves N times, and the left pointer moves at most N times in the whole run, not per step of the outer loop. So there are at most 2N moves. The method is correct when validity is monotone: if a window is invalid, every larger window containing it is invalid as well. That is the condition I check before I use it, for example positive numbers with a sum limit, or at most K distinct characters.

## 🧱 15. In-Place Operations — Why They Matter

In-place means using O(1) extra space (not counting the output).

Why care? Memory is finite. On large inputs, O(n) extra space can be the difference between passing and MLE (Memory Limit Exceeded).

**Common in-place tricks:**

- Use the sign of elements as a flag (mark visited by negating) — works only if values are positive
- Encode two pieces of information in one cell — arr[i] = arr[i] + n \* something then recover with % n
- XOR swap: a ^= b; b ^= a; a ^= b; — swaps without a temp variable (though compilers do this anyway)

## ♾️ 16. Circular Arrays

When you reach the last index and need to wrap around: use (i + 1) % n.

Why modulo? Because % naturally wraps any index back into [0, n-1].

**Circular arrays appear in:**

- Circular queues / deques
- Rotating arrays
- Problems where the window can "wrap" (like max circular subarray sum)

**Standard trick:** To handle a circular array of size n, duplicate it to size 2n and run your algorithm on the linear version.

## 🏗️ 17. Memory Layout Trivia Worth Knowing

- sizeof(arr) in C: Returns total bytes of the array — works only for stack arrays. On a pointer (like a function parameter), it returns the pointer size (8 bytes on 64-bit), not the array size. Classic bug.
- Array decay: In C/C++, passing an array to a function decays it to a pointer. You lose size information. That's why C functions take n as a separate parameter.
- std::array vs raw array in C++: std::array doesn't decay, knows its size, supports iterators, and is just as fast.
- Strings as arrays: A C-string "hello" is ['h','e','l','l','o','\\0'] — a char array with a null terminator. Forgetting the null terminator is one of the most common C bugs.

## 🎓 18. The Questions You Should Be Able to Answer Cold

**❓ Why is arr[i] O(1) but list[i] in a linked list O(n)?**

Array uses direct address computation. Linked list must traverse node by node.

**❓ If arrays are so fast, why do we ever use linked lists?**

O(1) insert/delete anywhere (no shifting), when you have a pointer to the node. Also, linked lists don't require contiguous memory.

**❓ What's the difference between size and capacity in a dynamic array?**

Size = number of elements currently stored. Capacity = total allocated slots. Size ≤ Capacity always.

**❓ Can two arrays share memory?**

Yes — this is a view or slice (Python memoryview, NumPy views). Modifying one modifies the other because they point to the same underlying memory.

**❓ What happens if you access arr[n] (one past the end) in C++?**

Undefined behavior. It might return garbage, crash, or silently corrupt other variables. The C++ standard gives the compiler permission to do literally anything.

**❓ What is a VLA (Variable Length Array)?**

An array whose size is determined at runtime, allocated on the stack. Supported in C99, optional in C11, not in standard C++. Dangerous for large sizes — stack overflow risk.

**❓ Why is memset faster than a loop for zeroing arrays?**

memset is implemented using SIMD instructions that zero multiple bytes per CPU cycle. A naive loop zeros one element per iteration.

## 🏁 Summary — The Core Mental Model

An array is a named, contiguous block of memory. Its name is a pointer to its first element. Every element is reachable in O(1) via arithmetic. This contiguity is its greatest strength (cache, random access) and its greatest weakness (costly insertion/deletion in the middle, fixed logical structure).

Everything in array theory — indexing, cache behavior, dynamic resizing, two pointers, prefix sums — is a consequence of or a response to this single fact.

## ⚡ Cheat Sheet

| Operation | Time | Note |
|---|---|---|
| Access by index | O(1) | base + i × size |
| Search | O(N), O(log N) if sorted | |
| Insert / delete at the end | O(1) amortised | |
| Insert / delete in the middle | O(N) | shifting |
| Range sum | O(1) after O(N) | prefix sums |
| Range add, read once | O(1) per update | difference array |
| Pair with sum in a sorted array | O(N) | two pointers |

> 🔑 Row-major loops for C++ 2D arrays, `(i + 1) % n` for circular access, `long long` for sums.
