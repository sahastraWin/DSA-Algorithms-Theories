# 📘 Bit Manipulation — Complete Theory

> 🎯 After these notes you can explain two's complement, use every classic bit trick with a reason why it works, and solve XOR and bitmask problems without memorising them.

> ⚠️ Corrected in this edition: Bitwise operations are not faster than addition on modern CPUs: AND, XOR, shifts and addition all take about one cycle. They are faster than division and modulo, and slightly faster than multiplication.

## 🗺️ Roadmap

```mermaid
flowchart LR
  A["Binary numbers"] --> B["Six operators"]
  B --> C["Set, clear, toggle, test"]
  C --> D["n & (n-1), n & -n"]
  B --> E["XOR tricks"]
  C --> F["Bitmask = set"]
  F --> G["Bitmask DP"]
```

## 🧠 1. What IS Bit Manipulation, Really?

At the hardware level, every integer is stored as a fixed-width sequence of bits (0s and 1s) in memory. Bit manipulation is the art of working directly on these bits using CPU-level operations that execute in a single clock cycle.

This is the single most important idea: bitwise operations are the fastest possible operations a CPU can perform — faster than addition, multiplication, division, and certainly faster than loops. One bitwise instruction does the work that might otherwise take several arithmetic steps.

In C++, the integer types and their bit widths:

```cpp
int8_t    →  8 bits   (range: -128 to 127)
int16_t   → 16 bits   (range: -32768 to 32767)
int32_t   → 32 bits   (range: ~-2.1B to ~2.1B)
int64_t   → 64 bits   (range: ~-9.2 × 10^18 to ~9.2 × 10^18)
uint32_t  → 32 bits   (unsigned, range: 0 to ~4.3B)
uint64_t  → 64 bits   (unsigned, range: 0 to ~1.8 × 10^19)
```

> ⚠ In competitive programming, always use int (32-bit) or long long (64-bit). Know which one you need before you start — overflow from using int when you needed long long is one of the most common bugs.

## 🔢 2. Binary Number System — The Foundation

Every integer has a unique binary representation. The rightmost bit is bit 0 (least significant bit, LSB), the leftmost is the most significant bit (MSB).

```text
Decimal 13  =  Binary 1101
               Bit positions:  3  2  1  0
               Bit values:     1  1  0  1
               Contribution:   8  4  0  1  =  13 ✅
```

Powers of 2 — memorize these cold:

```text
2^0  =  1
2^1  =  2
2^2  =  4
2^3  =  8
2^4  =  16
2^5  =  32
2^6  =  64
2^7  =  128
2^8  =  256
2^9  =  512
2^10 =  1024        (~1 thousand)
2^16 =  65536
2^20 =  1048576     (~1 million)
2^30 =  1073741824  (~1 billion)
2^31 =  2147483648  (~2.1 billion, INT_MAX + 1)
2^32 =  4294967296  (~4.3 billion)
2^63 ≈  9.2 × 10^18 (LLONG_MAX + 1)
```

Negative numbers — Two's Complement:

Modern computers store negative integers in two's complement format.

```text
To get -x from x:
  Step 1: Flip all bits (bitwise NOT)
  Step 2: Add 1

Example: -5 in 8-bit two's complement
  5   =  00000101
  ~5  =  11111010  (flip all bits)
  -5  =  11111011  (add 1)

Verification: 5 + (-5) = 00000101 + 11111011 = 100000000
              (the carry out of bit 7 is discarded for 8-bit → = 00000000 = 0 ✅)
```

Why two's complement? It allows the same hardware circuits to handle both addition and subtraction — subtraction is just adding the two's complement.

## ⚙️ 3. The Six Bitwise Operators

### 🔵 AND (&)

Output bit is 1 only if both input bits are 1.

```text
Truth table:   0 & 0 = 0
               0 & 1 = 0
               1 & 0 = 0
               1 & 1 = 1

Example:
  13 & 10:
  1101
& 1010
------
  1000  =  8
```

**Primary use:** Masking — isolating specific bits, checking if a bit is set.

### 🔵 OR (|)

Output bit is 1 if at least one input bit is 1.

```text
Truth table:   0 | 0 = 0
               0 | 1 = 1
               1 | 0 = 1
               1 | 1 = 1

Example:
  13 | 10:
  1101
| 1010
------
  1111  =  15
```

**Primary use:** Setting bits — turning specific bits ON.

### 🔵 XOR (^)

Output bit is 1 if the input bits are different.

```text
Truth table:   0 ^ 0 = 0
               0 ^ 1 = 1
               1 ^ 0 = 1
               1 ^ 1 = 0   ← This is the key property

Example:
  13 ^ 10:
  1101
^ 1010
------
  0111  =  7
```

**XOR golden properties:**

```text
a ^ a = 0          (any number XOR itself = 0)
a ^ 0 = a          (any number XOR 0 = itself)
a ^ b ^ a = b      (XOR is its own inverse)
XOR is commutative: a ^ b = b ^ a
XOR is associative: (a ^ b) ^ c = a ^ (b ^ c)
```

**Primary use:** Finding unique elements, toggling bits, swapping without temp variable.

### 🔵 NOT (\~)

Flips every bit — bitwise complement.

```text
~0 = 1,  ~1 = 0  (for each bit)

Example (32-bit int):
  ~5:
  ~00000000 00000000 00000000 00000101
 = 11111111 11111111 11111111 11111010
 = -6  (two's complement)

General rule: ~n = -(n + 1)
So: ~0 = -1,  ~5 = -6,  ~(-1) = 0
```

> ⚠ \~n on an int always gives a negative number for non-negative n because the sign bit gets flipped.

### 🔵 Left Shift (<<)

Shifts bits to the left by k positions. Equivalent to multiplying by 2^k.

```text
n << k  =  n × 2^k   (for non-negative n)

5 << 1  =  10   (5 × 2 = 10)
5 << 2  =  20   (5 × 4 = 20)
5 << 3  =  40   (5 × 8 = 40)
1 << 4  =  16   (the classic way to get 2^k)

Binary:
  00000101  << 2  =  00010100
```

> ⚠ Left shifting into or past the sign bit is undefined behavior in C++ for signed integers. Use 1LL << k instead of 1 << k when k ≥ 31.

```cpp
// DANGEROUS:
int x = 1 << 31;   // undefined behavior!

// SAFE:
long long x = 1LL << 31;  // fine
```

### 🔵 Right Shift (>>)

Shifts bits to the right by k positions.

```text
n >> k  =  n / 2^k   (integer division, rounds toward negative infinity)

20 >> 1  =  10    (20 / 2 = 10)
20 >> 2  =   5    (20 / 4 = 5)
21 >> 1  =  10    (21 / 2 = 10, rounds down)
-1 >> 1  =  -1    (arithmetic right shift fills with sign bit)
```

**Arithmetic vs Logical right shift:**

- Arithmetic (signed): Fills leftmost bits with the sign bit (preserves sign). This is what C++ does for int.
- Logical (unsigned): Fills leftmost bits with 0. This is what C++ does for unsigned int.

```cpp
int a = -8;
a >> 1;         // -4  (arithmetic, fills with 1s)

unsigned int b = 0xFFFFFFFF;
b >> 1;         // 0x7FFFFFFF (logical, fills with 0)
```

## 🧩 4. Fundamental Bit Operations — The Complete Toolkit

These are the atomic building blocks. Know all of them cold.

```cpp
// ─────────────────────────────────────────────
// CHECK if bit k is set (0-indexed from right)
// ─────────────────────────────────────────────
bool isSet(int n, int k) {
    return (n >> k) & 1;
    // OR equivalently: (n & (1 << k)) != 0
}

// ─────────────────────────────────────────────
// SET bit k (turn ON)
// ─────────────────────────────────────────────
int setBit(int n, int k) {
    return n | (1 << k);
}

// ─────────────────────────────────────────────
// CLEAR bit k (turn OFF)
// ─────────────────────────────────────────────
int clearBit(int n, int k) {
    return n & ~(1 << k);
}

// ─────────────────────────────────────────────
// TOGGLE bit k (flip 0→1 or 1→0)
// ─────────────────────────────────────────────
int toggleBit(int n, int k) {
    return n ^ (1 << k);
}

// ─────────────────────────────────────────────
// GET value of bit k (returns 0 or 1)
// ─────────────────────────────────────────────
int getBit(int n, int k) {
    return (n >> k) & 1;
}

// ─────────────────────────────────────────────
// COUNT set bits (popcount / Hamming weight)
// ─────────────────────────────────────────────
// Method 1: Built-in (fastest)
int countBits(int n) {
    return __builtin_popcount(n);    // for int
    // __builtin_popcountll(n)       // for long long
}

// Method 2: Brian Kernighan's trick — O(number of set bits)
int countBitsBK(int n) {
    int count = 0;
    while (n) {
        n &= (n - 1);  // removes the lowest set bit
        count++;
    }
    return count;
}

// Method 3: Check each bit — O(32)
int countBitsNaive(int n) {
    int count = 0;
    while (n) {
        count += n & 1;
        n >>= 1;
    }
    return count;
}

// ─────────────────────────────────────────────
// GET the lowest set bit (isolate rightmost 1)
// ─────────────────────────────────────────────
int lowestSetBit(int n) {
    return n & (-n);
    // OR: n & (~n + 1)  — same thing since -n = ~n + 1
}
// Example: n = 12 = 1100
// -n = -12 = ...11110100 (two's complement)
// n & (-n) = 0100 = 4  (rightmost set bit)

// ─────────────────────────────────────────────
// CLEAR the lowest set bit
// ─────────────────────────────────────────────
int clearLowestSetBit(int n) {
    return n & (n - 1);
}
// Example: n = 12 = 1100
// n - 1 = 11 = 1011
// n & (n-1) = 1000 = 8  (removed the rightmost 1)
// KEY INSIGHT: n & (n-1) == 0 iff n is a power of 2!

// ─────────────────────────────────────────────
// CHECK if n is a power of 2
// ─────────────────────────────────────────────
bool isPowerOf2(int n) {
    return n > 0 && (n & (n - 1)) == 0;
}
// Powers of 2 have exactly one set bit
// n-1 flips all bits up to and including that bit
// AND gives 0 iff there was only one set bit

// ─────────────────────────────────────────────
// GET position of highest set bit (floor log2)
// ─────────────────────────────────────────────
int highestSetBit(int n) {
    return 31 - __builtin_clz(n);   // count leading zeros
    // __builtin_clzll(n) for long long (use 63 - ...)
}

// ─────────────────────────────────────────────
// SWAP two numbers without temp variable
// ─────────────────────────────────────────────
void swapXOR(int& a, int& b) {
    a ^= b;
    b ^= a;
    a ^= b;
}
// ⚠ DANGER: If a and b are the same variable (a == b by reference),
// this sets the value to 0! Use swap(a, b) in production.
```

> 📁 Runnable file: `DSA Patterns/Bit Manipulation/Theory/01_Core_Bit_Operations.cpp`

## ⚡ 5. The n & (n-1) Trick — The Most Useful Bit Trick

n & (n-1) removes the lowest set bit of n. This single operation unlocks a huge class of problems.

```text
n     = 1101 0100  (binary of some number)
n-1   = 1101 0011  (borrows from lowest set bit, flips all bits below it)
n&(n-1)= 1101 0000  (the lowest set bit is gone)
```

**Applications:**

```cpp
// 1. Count set bits in O(popcount) time
int countSetBits(int n) {
    int count = 0;
    while (n) { n &= (n - 1); count++; }
    return count;
}

// 2. Check if power of 2
bool isPow2(int n) { return n > 0 && !(n & (n - 1)); }

// 3. Check if n is a power of 4
// Powers of 4: 1, 4, 16, 64, 256 → only bit positions 0, 2, 4, 6...
// Mask 0x55555555 = 01010101...01 (bits at even positions)
bool isPow4(int n) {
    return n > 0 && !(n & (n - 1)) && (n & 0x55555555);
}

// 4. Iterate over all set bits of n
while (n) {
    int lsb = n & (-n);      // isolate lowest set bit
    int pos = __builtin_ctz(n);  // position of lowest set bit
    // process bit at position 'pos'
    n &= (n - 1);            // remove it
}
```

> 📁 Runnable file: `DSA Patterns/Bit Manipulation/Theory/02_Clear_Lowest_Bit_Trick.cpp`

### 🎤 Interview Q&A

**❓ Why does `n & (n − 1)` remove the lowest set bit?**

Subtracting 1 borrows from the lowest set bit: that bit becomes 0 and all zeros below it become 1. The bits above stay the same. When we AND this with n, the upper bits survive, the lowest set bit is gone and everything below was 0 in n, so it stays 0. For example 12 is 1100, 11 is 1011, and the AND is 1000. This gives a popcount loop with one step per set bit, and the power-of-two test: n > 0 and n & (n − 1) equal to 0. The check n > 0 matters, because 0 would pass.

## 🎭 6. XOR — The Swiss Army Knife

XOR has uniquely powerful properties that make it indispensable.

### 🔵 Find the single unique element (all others appear twice)

```cpp
// XOR all elements — pairs cancel out (a ^ a = 0)
// What remains is the unique element
int findUnique(vector<int>& arr) {
    int result = 0;
    for (int x : arr)
        result ^= x;
    return result;
}
// arr = [2, 3, 2, 4, 4]
// 0 ^ 2 ^ 3 ^ 2 ^ 4 ^ 4 = 0 ^ (2^2) ^ 3 ^ (4^4) = 0 ^ 0 ^ 3 ^ 0 = 3 ✅
```

### 🔵 Find two unique elements (all others appear twice)

```cpp
pair<int,int> findTwoUnique(vector<int>& arr) {
    int xorAll = 0;
    for (int x : arr) xorAll ^= x;
    // xorAll = a ^ b (the two unique elements)

    // Find a bit where a and b differ
    // (xorAll has that bit set, since a and b differ there)
    int diffBit = xorAll & (-xorAll);  // rightmost set bit

    // Divide elements into two groups:
    // Group 1: bit is set (contains exactly one of a, b)
    // Group 2: bit is not set (contains exactly the other)
    int a = 0, b = 0;
    for (int x : arr) {
        if (x & diffBit) a ^= x;
        else             b ^= x;
    }
    return {a, b};
}
```

### 🔵 Missing number (0 to n, one missing)

```cpp
int missingNumber(vector<int>& arr) {
    int n = arr.size();
    int result = 0;
    for (int i = 0; i <= n; i++) result ^= i;
    for (int x : arr) result ^= x;
    return result;
    // Each present number cancels itself out
    // The missing number has no pair → remains
}
// Alternative: result = n*(n+1)/2 - sum(arr)
```

### 🔵 XOR Swap

```cpp
// Swap a and b without temp variable
a ^= b;   // a = a ^ b
b ^= a;   // b = b ^ (a ^ b) = a
a ^= b;   // a = (a ^ b) ^ a = b
```

> 📁 Runnable file: `DSA Patterns/Bit Manipulation/Theory/03_XOR_Unique_Elements.cpp`

### 🎤 Interview Q&A

**❓ In an array every number appears twice except two. How do you find both in O(1) space?**

The XOR of all numbers equals a ^ b, because equal pairs cancel. It is not zero, since a and b differ, so it has at least one set bit, and at that bit a and b are different. I take the lowest set bit and split the array into numbers with and without it. Equal numbers go to the same group, and a and b go to different groups. The XOR of each group is one of the answers. That is two passes and O(1) memory. If every other number appears three times, XOR does not cancel, and I count each bit modulo 3.

**❓ Why is the XOR swap a bad idea in real code?**

It fails when both references point to the same variable, because x ^= x sets it to 0 and the value is lost. It also creates a chain of dependent operations, while a normal swap with a temporary is optimised by the compiler to register moves. So it is a nice exercise about XOR being its own inverse, but `std::swap` is correct, clear and at least as fast.

## 🪟 7. Bitmask — Representing Sets

A bitmask is an integer where each bit represents membership in a set. If bit i is 1, element i is in the set. This gives O(1) set operations on sets of up to 32 or 64 elements.

```cpp
// Universe: elements 0 to 4 (5 elements)

int empty = 0;           // {} — empty set
int full  = (1 << 5) - 1; // {0,1,2,3,4} — full set = 11111 = 31

// Add element i to set S
int add(int S, int i) { return S | (1 << i); }

// Remove element i from set S
int rem(int S, int i) { return S & ~(1 << i); }

// Check if element i is in set S
bool has(int S, int i) { return (S >> i) & 1; }

// Union of two sets
int unite(int A, int B) { return A | B; }

// Intersection of two sets
int intersect(int A, int B) { return A & B; }

// Difference A - B (elements in A but not B)
int diff(int A, int B) { return A & ~B; }

// Complement of A in universe U
int complement(int A, int U) { return A ^ U; }

// Size of set (number of elements)
int size(int S) { return __builtin_popcount(S); }

// Check if A is a subset of B
bool isSubset(int A, int B) { return (A & B) == A; }
```

### 🔵 Iterating Over All Subsets

```cpp
// All subsets of a set S (including empty set and S itself)
// Time: O(2^popcount(S))
for (int sub = S; sub > 0; sub = (sub - 1) & S) {
    // process subset 'sub'
}
// After the loop, don't forget the empty subset (sub = 0)

// All subsets of {0, 1, ..., n-1}
// Time: O(2^n × n) total for all subsets
for (int mask = 0; mask < (1 << n); mask++) {
    // mask is a subset of {0,1,...,n-1}
    for (int i = 0; i < n; i++) {
        if (mask & (1 << i)) {
            // element i is in this subset
        }
    }
}
```

### 🔵 Iterating Over All Subsets of All Subsets — O(3^n)

```cpp
// For each subset, iterate over all its subsets
// Total iterations across all masks = 3^n
// (Each element is either: not in outer, not in inner, or in both → 3 choices)
for (int mask = 0; mask < (1 << n); mask++) {
    for (int sub = mask; sub > 0; sub = (sub - 1) & mask) {
        // sub is a subset of mask
    }
    // don't forget empty subset
}
```

> 📁 Runnable file: `DSA Patterns/Bit Manipulation/Theory/04_Bitmask_as_Set.cpp`

### 🎤 Interview Q&A

**❓ Why is iterating over all submasks of all masks O(3^N)?**

Look at one element: it can be outside the mask, inside the mask but outside the submask, or inside both. These three choices are independent for each of the N elements, so there are 3^N pairs. The loop sub = (sub − 1) & mask visits every submask exactly once, in decreasing order, because subtracting 1 and masking gives the next smaller number that uses only bits of the mask. For N = 16 that is about 43 million steps, which is fine.

## 🎯 8. Bitmask DP — The Power Combination

When a DP problem involves choosing subsets of a small set (n ≤ 20), bitmask DP compresses the state into an integer.

**State:** dp[mask] = answer for the subset represented by mask

Classic — TSP (Traveling Salesman Problem):

```cpp
// dp[mask][i] = min cost to visit all cities in 'mask', ending at city i
// Start at city 0

int tsp(vector<vector<int>>& dist, int n) {
    int FULL = (1 << n) - 1;
    vector<vector<int>> dp(1 << n, vector<int>(n, INT_MAX));
    dp[1][0] = 0;  // visited only city 0, currently at city 0

    for (int mask = 1; mask < (1 << n); mask++) {
        for (int u = 0; u < n; u++) {
            if (!(mask & (1 << u))) continue;     // u not in mask
            if (dp[mask][u] == INT_MAX) continue; // unreachable

            for (int v = 0; v < n; v++) {
                if (mask & (1 << v)) continue;    // v already visited
                int newMask = mask | (1 << v);
                dp[newMask][v] = min(dp[newMask][v],
                                     dp[mask][u] + dist[u][v]);
            }
        }
    }

    int ans = INT_MAX;
    for (int u = 1; u < n; u++)
        if (dp[FULL][u] != INT_MAX)
            ans = min(ans, dp[FULL][u] + dist[u][0]);
    return ans;
}
// Time: O(2^n × n²),  Space: O(2^n × n)
// Feasible for n ≤ 20
```

Classic — Minimum cost to assign tasks to workers:

```cpp
// dp[mask] = min cost to complete tasks represented by mask
// (mask has k bits set → k workers used so far, each on one task)

int assignTasks(vector<vector<int>>& cost, int n) {
    vector<int> dp(1 << n, INT_MAX);
    dp[0] = 0;

    for (int mask = 0; mask < (1 << n); mask++) {
        if (dp[mask] == INT_MAX) continue;
        int worker = __builtin_popcount(mask); // next worker to assign
        if (worker == n) continue;

        for (int task = 0; task < n; task++) {
            if (mask & (1 << task)) continue;  // task already assigned
            dp[mask | (1 << task)] = min(
                dp[mask | (1 << task)],
                dp[mask] + cost[worker][task]
            );
        }
    }

    return dp[(1 << n) - 1];
}
```

> 📁 Runnable file: `DSA Patterns/Bit Manipulation/Theory/05_Bitmask_DP.cpp`

## 🔁 9. Bit Tricks for Arithmetic

Bit operations can replace arithmetic for specific operations — much faster.

```cpp
// ─────────────────────────────────────────────
// MULTIPLY and DIVIDE by powers of 2
// ─────────────────────────────────────────────
int n = 13;
n << 1;    // n * 2   = 26
n << 3;    // n * 8   = 104
n >> 1;    // n / 2   = 6  (integer division)
n >> 2;    // n / 4   = 3

// ─────────────────────────────────────────────
// MODULO by power of 2
// ─────────────────────────────────────────────
// n % (2^k) == n & (2^k - 1)  (only for POSITIVE n)
n & 1;     // n % 2   (check if odd)
n & 3;     // n % 4
n & 7;     // n % 8
n & 15;    // n % 16
// General: n & ((1 << k) - 1)  = n % 2^k

// ─────────────────────────────────────────────
// CHECK if ODD or EVEN
// ─────────────────────────────────────────────
bool isOdd(int n)  { return n & 1; }
bool isEven(int n) { return !(n & 1); }

// ─────────────────────────────────────────────
// ABSOLUTE VALUE without branching
// ─────────────────────────────────────────────
int absVal(int n) {
    int mask = n >> 31;  // -1 if negative, 0 if positive (arithmetic shift)
    return (n ^ mask) - mask;
    // if n >= 0: mask = 0,  (n ^ 0) - 0 = n
    // if n < 0:  mask = -1, (n ^ -1) - (-1) = (~n) + 1 = -n
}

// ─────────────────────────────────────────────
// MINIMUM and MAXIMUM without branching
// ─────────────────────────────────────────────
int bitwiseMin(int a, int b) {
    return b ^ ((a ^ b) & -(a < b));
}
int bitwiseMax(int a, int b) {
    return a ^ ((a ^ b) & -(a < b));
}
// Note: These are clever but harder to read. In practice, use std::min/max.

// ─────────────────────────────────────────────
// ROUND UP to next power of 2
// ─────────────────────────────────────────────
int nextPow2(int n) {
    if (n <= 0) return 1;
    n--;
    n |= n >> 1;
    n |= n >> 2;
    n |= n >> 4;
    n |= n >> 8;
    n |= n >> 16;
    return n + 1;
}
// Fills all bits below the highest set bit with 1s, then adds 1
// 5 (101) → 4 (100) → fill → 7 (111) → +1 → 8 (1000) ✅

// ─────────────────────────────────────────────
// SIGN of a number
// ─────────────────────────────────────────────
int sign(int n) {
    return (n > 0) - (n < 0);  // 1, 0, or -1
    // Bit trick: 1 | (n >> 31) — but this gives 1 for positive, -1 for negative, 1 for zero
}
```

> 📁 Runnable file: `DSA Patterns/Bit Manipulation/Theory/06_Arithmetic_Bit_Tricks.cpp`

## 🌀 10. Gray Code

Gray code is a sequence of n-bit numbers where consecutive numbers differ by exactly one bit. Critical in error correction and digital communication.

```text
Decimal:  0   1   2   3   4   5   6   7
Binary:  000 001 010 011 100 101 110 111
Gray:    000 001 011 010 110 111 101 100
```

```cpp
// Convert integer n to Gray code
int toGray(int n) {
    return n ^ (n >> 1);
}

// Convert Gray code g back to integer
int fromGray(int g) {
    int n = 0;
    for (; g; g >>= 1)
        n ^= g;
    return n;
}
```

Why n ^ (n >> 1) gives Gray code: When you go from n to n+1, the binary representation changes at multiple positions (due to carries). XOR-ing with the right-shifted version cancels out all but the highest changed bit, ensuring only one bit changes.

> 📁 Runnable file: `DSA Patterns/Bit Manipulation/Theory/07_Gray_Code.cpp`

## 🔢 11. Bit Counting Tricks — All Variants

```cpp
// Count set bits (popcount)
__builtin_popcount(n)    // int
__builtin_popcountll(n)  // long long

// Count leading zeros (from MSB)
__builtin_clz(n)         // int  (undefined for n = 0!) __builtin_clzll(n)       // long long

// Count trailing zeros (from LSB)
__builtin_ctz(n)         // int  (undefined for n = 0!) __builtin_ctzll(n)       // long long

// Position of lowest set bit = __builtin_ctz(n)
// Position of highest set bit = 31 - __builtin_clz(n)

// Examples:
__builtin_popcount(7)  // 3   (111 has 3 ones) __builtin_clz(1)       // 31  (1 = 00...001, 31 leading zeros)
__builtin_ctz(12)      // 2   (1100, 2 trailing zeros)
```

DP to count bits for all numbers 0..n:

```cpp
vector<int> countBitsDP(int n) {
    vector<int> dp(n + 1, 0);
    for (int i = 1; i <= n; i++)
        dp[i] = dp[i >> 1] + (i & 1);
        // dp[i] = dp[i/2] + (is i odd?)
        // Right shift removes LSB, recursing on i/2
    return dp;
}
```

**Why this works:** i >> 1 has the same bits as i except for the LSB. So popcount(i) = popcount(i/2) + (i & 1).

> 📁 Runnable file: `DSA Patterns/Bit Manipulation/Theory/08_Counting_Bits_DP.cpp`

## 🧩 12. XOR Prefix — Range XOR Queries

Just like prefix sums for range sum queries, prefix XOR handles range XOR queries in O(1).

```cpp
// XOR of arr[l..r] = prefix[r] ^ prefix[l-1]
// Because prefix[r]   = arr[0] ^ arr[1] ^ ... ^ arr[r]
//       prefix[l-1]   = arr[0] ^ arr[1] ^ ... ^ arr[l-1]
// XOR of these cancels everything before l, leaving arr[l..r]

vector<int> buildXORPrefix(vector<int>& arr) {
    int n = arr.size();
    vector<int> prefix(n + 1, 0);
    for (int i = 0; i < n; i++)
        prefix[i + 1] = prefix[i] ^ arr[i];
    return prefix;
}

int rangeXOR(vector<int>& prefix, int l, int r) {
    return prefix[r + 1] ^ prefix[l];
}
```

> 📁 Runnable file: `DSA Patterns/Bit Manipulation/Theory/09_Range_XOR_Queries.cpp`

## 🎯 13. Bit Manipulation in Competitive Programming

### 🔵 Check if two integers have opposite signs

```cpp
bool oppositeSigns(int a, int b) {
    return (a ^ b) < 0;
    // XOR of two numbers with opposite signs has MSB (sign bit) = 1 → negative
}
```

### 🔵 Turn off the rightmost consecutive 1s

```cpp
// n = 10111100
// Result should be 10000000 (turn off trailing block of 1s)
int turnOffTrailing1s(int n) {
    return ((n | (n - 1)) + 1) & n;
}
```

### 🔵 Reverse bits of a 32-bit integer

```cpp
uint32_t reverseBits(uint32_t n) {
    uint32_t result = 0;
    for (int i = 0; i < 32; i++) {
        result = (result << 1) | (n & 1);
        n >>= 1;
    }
    return result;
}
```

### 🔵 Hamming distance between two integers

```cpp
// Number of positions where bits differ
int hammingDistance(int a, int b) {
    return __builtin_popcount(a ^ b);
    // XOR gives 1 at every position where bits differ
    // popcount counts those positions
}
```

### 🔵 Single Number III — Two unique elements, rest appear twice

```cpp
vector<int> singleNumber3(vector<int>& nums) {
    int xorAll = 0;
    for (int x : nums) xorAll ^= x;

    // Rightmost bit where the two unique numbers differ
    int diffBit = xorAll & (-xorAll);

    int a = 0, b = 0;
    for (int x : nums) {
        if (x & diffBit) a ^= x;
        else             b ^= x;
    }
    return {a, b};
}
```

### 🔵 Maximum XOR of two numbers in array

```cpp
// Use Trie of binary representations
// For each number, greedily try to pick the bit that gives XOR = 1
int findMaximumXOR(vector<int>& nums) {
    int maxXOR = 0, mask = 0;

    for (int i = 31; i >= 0; i--) {
        mask |= (1 << i);
        unordered_set<int> prefixes;
        for (int n : nums)
            prefixes.insert(n & mask);

        int candidate = maxXOR | (1 << i);
        for (int p : prefixes) {
            if (prefixes.count(candidate ^ p)) {
                maxXOR = candidate;
                break;
            }
        }
    }
    return maxXOR;
}
```

### 🔵 Sum of XOR of all subsets

```cpp
// For each bit position, count how many subsets have that bit set in XOR
// A bit is set in XOR of subset iff ODD number of elements in subset have it set
// If k elements have bit b set, contribution = 2^(n-1) * (that bit value)
// (for any bit that appears at least once in array)
int subsetXORSum(vector<int>& nums) {
    int orAll = 0;
    for (int x : nums) orAll |= x;
    return orAll * (1 << ((int)nums.size() - 1));
}
```

> 📁 Runnable file: `DSA Patterns/Bit Manipulation/Theory/10_CP_Bit_Problems.cpp`

## 🔴 14. Edge Cases and Common Pitfalls

🔴 Shifting by negative amount or amount ≥ bit width: n << -1 and n << 32 are both undefined behavior in C++.

```cpp
// DANGEROUS:
int n = 1;
int shift = 32;
n << shift;     // undefined behavior!

// SAFE:
if (shift < 32) n << shift;
```

🔴 Right shift on negative numbers: Behavior of >> on negative signed integers is implementation-defined in C++03, but arithmetic (sign-extending) in C++20. In practice, all modern compilers do arithmetic right shift for signed types.

```cpp
int n = -8;    // 11111000 (in 8-bit)
n >> 1;        // 11111100 = -4  (arithmetic, fills with sign bit)
// Note: -8 / 2 = -4, so this is consistent
```

🔴 Integer overflow with shifts:

```cpp
1 << 31;       // undefined behavior for int (overflows into sign bit)
1u << 31;      // fine for unsigned — gives 2147483648
1LL << 31;     // fine for long long — gives 2147483648LL
1LL << 63;     // fine — gives LLONG_MIN (most negative long long)
1LL << 64;     // undefined behavior again!
```

🔴 XOR swap when a and b alias the same variable:

```cpp
int arr[] = {1, 2, 3};
int i = 1;
// If you try to swap arr[i] with arr[i]:
arr[i] ^= arr[i];  // arr[i] = 0 — DESTROYED!
// Use std::swap which handles aliasing correctly
```

🔴 Using \~ to get all-ones mask:

```cpp
int mask = ~0;         // -1 in two's complement = all 1s (32 bits)
long long mask = ~0LL; // all 1s for 64 bits
// Don't use ~0 when you need a 64-bit mask — it'll be a 32-bit mask!
```

🔴 Operator precedence — &, |, ^ have LOWER precedence than ==, !=, +, -:

```cpp
// WRONG:
if (n & 1 == 0)  // parsed as n & (1 == 0) = n & 0 = 0 always!

// CORRECT:
if ((n & 1) == 0)  // always use parentheses with bitwise ops in conditions
```

This is one of the most common silent bugs in bit manipulation code. Always parenthesize bitwise operations.

## 📐 15. Two's Complement — Deep Dive

Understanding two's complement is essential for predicting behavior of bitwise ops on negative numbers.

```text
8-bit two's complement range:
  0000 0000  =   0
  0000 0001  =   1
  ...
  0111 1111  =  127    (INT_MAX for 8-bit)
  1000 0000  = -128    (INT_MIN for 8-bit, also ~127 + 1 = -127 + (-1) ?)
  1000 0001  = -127
  ...
  1111 1110  =  -2
  1111 1111  =  -1

Key observations:
  -1  = all 1s  (0xFF...FF)
   0  = all 0s  (0x00...00)
  -n  = ~n + 1  (negate = flip bits + 1)
  ~n  = -(n+1)  = -n - 1

Special case: INT_MIN has no positive counterpart!
  -INT_MIN would overflow because INT_MAX = INT_MIN - 1 (in absolute value)
  In 8-bit: -(-128) = 128 which doesn't fit → wraps back to -128!
```

### 🎤 Interview Q&A

**❓ Why do computers use two's complement for negative numbers?**

With it, the same adder circuit works for positive and negative numbers, because −x is stored as 2^32 − x and carries out of the top bit are dropped. There is also only one zero, while sign-and-magnitude has +0 and −0. The price is an asymmetric range: INT_MIN has no positive partner, so −INT_MIN and abs(INT_MIN) overflow, which is undefined behaviour in C++. That is why reversing or negating an int in an interview problem should be done in long long.

## 🌐 16. Bitsets — Compact Bit Arrays

When you need more than 64 bits, use std::bitset or a manual bit array.

```cpp
#include <bitset>

bitset<1000> bs;          // 1000 bits, all 0
bs.set(5);                // set bit 5
bs.reset(5);              // clear bit 5
bs.flip(5);               // toggle bit 5
bs.test(5);               // check bit 5
bs.count();               // number of set bits
bs.size();                // 1000
bs.any();                 // is any bit set?
bs.none();                // is no bit set?
bs.all();                 // are all bits set?

// Bitwise ops on bitsets
bitset<8> a("10110100");
bitset<8> b("01101010");
a & b;   // AND
a | b;   // OR
a ^ b;   // XOR
~a;      // NOT
a << 2;  // left shift
a >> 2;  // right shift

// Convert
a.to_string();     // "10110100"
a.to_ulong();      // as unsigned long
a.to_ullong();     // as unsigned long long
```

Bitset for Sieve of Eratosthenes — memory efficient:

```cpp
const int MAXN = 1e7;
bitset<MAXN + 1> isComposite;

void sieve() {
    isComposite[0] = isComposite[1] = 1;
    for (int i = 2; i * i <= MAXN; i++) {
        if (!isComposite[i]) {
            for (int j = i * i; j <= MAXN; j += i)
                isComposite[j] = 1;
        }
    }
}
// Uses only MAXN/8 bytes instead of MAXN bytes — 8x memory reduction
```

> 📁 Runnable file: `DSA Patterns/Bit Manipulation/Theory/11_Bitset_Sieve.cpp`

## 🎓 17. The Questions You Should Answer Cold

**❓ What is n & (-n) and why does it isolate the lowest set bit?**

-n in two's complement = \~n + 1. The +1 propagates a carry through all the trailing zeros and the lowest set bit, flipping them. n & (-n) keeps only the bit where both n and -n have a 1 — which is exactly the lowest set bit.

**❓ Why is n & (n-1) == 0 the check for power of 2?**

Powers of 2 have exactly one bit set. n-1 flips that bit and all bits below it. ANDing them gives 0. For any non-power-of-2, there are at least two set bits, and n-1 can only eliminate the lowest one, leaving at least one other.

**❓ What's the difference between arithmetic and logical right shift?**

Arithmetic preserves the sign bit (fills with 1s for negative numbers). Logical always fills with 0s. C++ uses arithmetic for signed integers and logical for unsigned.

**❓ Why must you use parentheses with bitwise operators in conditions?**

Bitwise &, |, ^ have lower operator precedence than comparison operators ==, !=, <, >. Without parentheses, n & 1 == 0 parses as n & (1 == 0) = n & 0 = 0.

**❓ What happens when you shift by an amount ≥ the bit width?**

Undefined behavior in C++. The result on x86 hardware is that only the low 5 bits of the shift amount are used (so n << 32 = n << 0 = n on x86), but this is NOT guaranteed by the standard.

**❓ How many subsets does a set of n elements have, and how does a bitmask represent them?**

2^n subsets. A k-bit number can represent all subsets of a k-element set — bit i being 1 means element i is included. This gives O(1) set union, intersection, and membership test.

**❓ Why is \_\_builtin\_popcount faster than a loop?**

Modern CPUs have a dedicated POPCNT instruction that counts set bits in a single clock cycle. \_\_builtin\_popcount compiles directly to this instruction.

## 🔢 18. Important Bit Patterns to Memorize

```text
0x55555555  =  0101 0101 0101 0101 0101 0101 0101 0101
              (bits at even positions set — for power of 4 check)

0xAAAAAAAA  =  1010 1010 1010 1010 1010 1010 1010 1010
              (bits at odd positions set — complement of above)

0x0F0F0F0F  =  0000 1111 0000 1111 0000 1111 0000 1111
              (alternating nibbles)

0x00FF00FF  =  alternating bytes (low bytes of each pair)

0x0000FFFF  =  lower 16 bits set

INT_MAX     =  0x7FFFFFFF  =  0111...1111  (all bits except sign bit)
INT_MIN     =  0x80000000  =  1000...0000  (only sign bit)
-1          =  0xFFFFFFFF  =  1111...1111  (all bits set)

LLONG_MAX   =  0x7FFFFFFFFFFFFFFF
LLONG_MIN   =  0x8000000000000000
```

## 🏁 Summary — The Core Mental Model

Bit manipulation is thinking at the level of individual bits instead of whole numbers. Every integer is a container of independent boolean flags, and bitwise operators are the tools to read and write those flags at hardware speed.

**The four fundamental insights:**

1. AND masks bits — use it to isolate, check, or clear specific bits
2. OR sets bits — use it to turn bits ON
3. XOR toggles bits — use it to flip, find differences, and exploit self-cancellation
4. Shifts multiply/divide by 2 — and also move the bit pattern itself

The power hierarchy of bit manipulation:

- Single bit operations → O(1) check, set, clear, toggle
- Counting set bits → O(popcount) with Kernighan, O(1) with \_\_builtin\_popcount
- Subset representation → bitmask encodes entire set in one integer
- Bitmask DP → exponential state spaces made tractable for small n
- XOR tricks → linear-time uniqueness and pairing problems

Everything in bit manipulation — from the elegance of n & (n-1) clearing the lowest set bit, to the magic of XOR cancellation, to the compactness of bitmask DP — flows from one fact: an integer is just an array of 32 or 64 independent bits, and bitwise operators act on all of them simultaneously in a single instruction. 🚀

## ⚡ Cheat Sheet

| Task | Expression |
|---|---|
| Test, set, clear, toggle bit i | (n>>i)&1, n\|(1<<i), n&~(1<<i), n^(1<<i) |
| Lowest set bit, remove it | n & -n, n & (n-1) |
| Power of two | n > 0 && !(n & (n-1)) |
| Multiply, divide, mod by 2^k | n<<k, n>>k, n & ((1<<k)-1) |
| All submasks | for (s = m; s; s = (s-1) & m) |
| Range XOR | pre[r+1] ^ pre[l] |
| Gray code | n ^ (n>>1) |

> 🔑 Use `1LL << i` for i ≥ 31, unsigned for logical shifts, and parentheses around `&`, `|`, `^` in conditions.
